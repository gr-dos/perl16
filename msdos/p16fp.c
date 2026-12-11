/*
 * perl16: numeric tests that wcc -fpc would get wrong, for the runtime
 * build (p16fp.h; #16).
 */

#include <string.h>
#include "p16fp.h"

volatile double p16_zero = 0.0;

/* A NaN by its bits: all ones in the exponent, a non-zero fraction. No
 * helper is called, so this is right whatever the compiler does with a
 * comparison. */
int
p16_isnan(double x)
{
    unsigned short *w = (unsigned short *)&x;	/* w[3]: bits 63..48 */

    return (w[3] & 0x7FF0) == 0x7FF0
	&& ((w[3] & 0x000F) | w[2] | w[1] | w[0]) != 0;
}

/* a > b and a >= b, false when either is a NaN */
int
p16_gt(double a, double b)
{
    return !p16_isnan(a) && !p16_isnan(b) && a > b;
}

int
p16_ge(double a, double b)
{
    return !p16_isnan(a) && !p16_isnan(b) && a >= b;
}

/*
 * What sprintf(s, "%.20g", x) gives for x, a whole number with |x| <
 * 2^31: its digits, with a '-' if negative. str_2ptr() calls this first,
 * because libkitchen16's %g works in software floating point and is
 * most of the time Perl takes to turn a loop counter into text (#34).
 * Returns the length written, or 0, writing nothing, for anything else:
 * a fraction, a larger number, -0.0 ("%.20g" gives "-0"), an infinity
 * or a NaN. Every test of x here calls a helper or reads its bits, and
 * NaNs are out before the > comparison, so -fpc gets none wrong.
 */
int
p16_intstr(char *s, double x)
{
    unsigned short *w = (unsigned short *)&x;	/* w[3]: bits 63..48 */
    char buf[11], *p = buf + sizeof buf;
    unsigned long u;
    unsigned v;
    long l;
    int n;

    if ((w[3] & 0x7FF0) == 0x7FF0)		/* an infinity or a NaN */
	return 0;
    if (!(x < 2147483648.0 && x > -2147483648.0))
	return 0;
    l = (long)x;
    if ((double)l != x)
	return 0;
    if (l == 0 && (w[3] & 0x8000))		/* -0.0 */
	return 0;
    u = l < 0 ? 0UL - (unsigned long)l : (unsigned long)l;
    while (u > 0xFFFFUL) {			/* long division: helpers */
	unsigned long q = u / 10;

	*--p = (char)('0' + (unsigned)(u - q * 10));
	u = q;
    }
    v = (unsigned)u;				/* 16 bits: the 8086's own */
    do {
	*--p = (char)('0' + v % 10);
	v /= 10;
    } while (v);
    if (l < 0)
	*--p = '-';
    n = (int)(buf + sizeof buf - p);
    memcpy(s, p, n);
    s[n] = '\0';
    return n;
}
