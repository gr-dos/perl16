/*
 * WCOUNT PROGRAM ARGUMENTS: run PROGRAM, counting the DOS writes (INT 21h
 * function 40h) it makes, and print the counts on standard output after
 * its own output:
 *
 *   wcount: N to standard output, M to files
 *
 * "standard output" is handle 1; "files" are handles 5 and up, the ones a
 * program opens itself (0 to 4 are DOS's standard handles). It exits with
 * PROGRAM's status. ARGUMENTS are passed on exactly as typed. #31 uses it
 * to show that the runtime build buffers its output (tests/smoke-rt) and
 * to count the writes of scripts/bench's print workload. A small-model
 * test tool with Open Watcom's runtime, like ERR2OUT.EXE: never to be
 * published.
 */

#include <stdio.h>
#include <string.h>
#include <process.h>
#include <dos.h>

static void (__interrupt __far *old21)(void);
static volatile unsigned long nout, nfile;

static void __interrupt __far
hook(union INTPACK r)
{
    if (r.h.ah == 0x40) {
	if (r.w.bx == 1)
	    nout++;
	else if (r.w.bx >= 5)
	    nfile++;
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
	fputs("usage: WCOUNT PROGRAM ARGUMENTS\n", stderr);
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
    printf("wcount: %lu to standard output, %lu to files\n", nout, nfile);
    return rc;
}
