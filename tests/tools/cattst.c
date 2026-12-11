/*
 * CATTST: copy standard input to standard output, byte for byte, then
 * print "cattst: N bytes". tests/smoke-rt reads a write pipe with it
 * (open(P, "|CATTST"), #31): DOSBox-X has no command that reads its
 * standard input. A small-model test tool with Open Watcom's runtime,
 * like ERR2OUT.EXE: never to be published.
 */

#include <stdio.h>
#include <io.h>
#include <fcntl.h>

int
main(void)
{
    static char buf[512];
    unsigned long total = 0;
    int n;

    setmode(0, O_BINARY);
    setmode(1, O_BINARY);
    while ((n = read(0, buf, sizeof buf)) > 0) {
	if (write(1, buf, n) != n)
	    return 1;
	total += n;
    }
    printf("cattst: %lu bytes\n", total);
    return n < 0;
}
