/*
 * WFAIL PROGRAM ARGUMENTS: run PROGRAM, making some of its DOS writes
 * (INT 21h function 40h) fail, and print on standard output after its
 * own output:
 *
 *   wfail: N writes failed
 *
 * A write to a file (handle 5 and up) whose data starts with "~" fails
 * with DOS error 5 (access denied, EACCES) the first time, passes the
 * second, fails the third, and so on: so a test can make one flush of
 * pending output fail, see what the operation that flushed did, and
 * have the retry at close write the output. Every other write goes to
 * DOS. It exits with PROGRAM's status. ARGUMENTS are passed on exactly
 * as typed. #31 uses it (tests/smoke-rt/bufflush.pl) to check that a
 * failed flush stops the operation that needed it. A small-model test
 * tool with Open Watcom's runtime, like WCOUNT.EXE: never to be
 * published.
 */

#include <stdio.h>
#include <string.h>
#include <process.h>
#include <dos.h>

static void (__interrupt __far *old21)(void);
static volatile unsigned long ntilde, nfail;

static void __interrupt __far
hook(union INTPACK r)
{
    if (r.h.ah == 0x40 && r.w.bx >= 5 && r.w.cx != 0
      && *(char __far *)MK_FP(r.w.ds, r.w.dx) == '~') {
	if (ntilde++ % 2 == 0) {
	    nfail++;
	    r.w.ax = 5;
	    r.w.flags |= INTR_CF;
	    return;
	}
    }
    _chain_intr(old21);
}

int
main(void)
{
    static char line[130];
    char *prog, *args;
    int rc;

    getcmd(line);
    for (prog = line; *prog == ' ' || *prog == '\t'; prog++)
	;
    if (*prog == '\0') {
	fputs("usage: WFAIL PROGRAM ARGUMENTS\n", stderr);
	return 255;
    }
    for (args = prog; *args != '\0' && *args != ' ' && *args != '\t'; args++)
	;
    if (*args != '\0')
	*args++ = '\0';
    fflush(stdout);
    old21 = _dos_getvect(0x21);
    _dos_setvect(0x21, hook);
    rc = spawnl(P_WAIT, prog, prog, args, (char *)0);
    _dos_setvect(0x21, old21);
    if (rc < 0) {
	perror(prog);
	return 255;
    }
    printf("wfail: %lu writes failed\n", nfail);
    return rc;
}
