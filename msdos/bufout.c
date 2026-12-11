/*
 * Buffered output streams for the runtime build (#31;
 * docs/M3-RUNTIME-AUDIT.md, section 11.7).
 *
 * libc16 starts every stream unbuffered and leaves the policy to the
 * program (its docs/spec/stdio.md, "Buffering"), so without this each
 * item Perl prints is a DOS write. p16_bufout() gives a stream Perl
 * writes a buffer from libc16's heap, outside DGROUP:
 *
 * - a character device (the console, PRN, NUL: isatty) is line-buffered,
 *   so each line appears when it is finished, and libc16 writes it
 *   before any stream reads from DOS, so a prompt without a newline
 *   appears before <STDIN> is read;
 * - anything else, a file, is fully buffered, in P16_FILEBUF bytes.
 *
 * Perl calls it for STDOUT at startup (perly.c) and for each handle it
 * opens for writing (doio.c), but never for STDERR, which stays
 * unbuffered as C89 7.9.3 has it. If the buffer can't be had, setvbuf()
 * fails with ENOMEM and leaves the stream unbuffered, which is slower
 * but correct, so its result is ignored and errno is kept.
 *
 * libc16 writes pending output at exit(), fclose(), fflush(), fseek(),
 * and before system(), libc16_systeme() and the spawn functions run a
 * child (and runs no child if that write fails). Perl flushes before
 * writing to a stream's handle itself (syswrite, binmode, a duplicated
 * handle; patch 0013). Output pending when Perl ends any other way (a
 * stack overflow, stk16.asm; Ctrl-C) is lost.
 */

#include <stdio.h>
#include <errno.h>
#include <io.h>
#include "bufout.h"

#ifndef P16_FILEBUF
#define P16_FILEBUF BUFSIZ
#endif

void
p16_bufout(FILE *fp)
{
    int e = errno;

    if (fp != NULL && fp != stderr) {
	if (isatty(fileno(fp)))
	    (void)setvbuf(fp, NULL, _IOLBF, BUFSIZ);
	else
	    (void)setvbuf(fp, NULL, _IOFBF, P16_FILEBUF);
    }
    errno = e;
}
