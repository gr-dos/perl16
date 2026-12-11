/*
 * Reopening STDOUT and STDERR in the runtime build.
 *
 * libc16's stdout and stderr are objects of their own, not slots of its
 * stream table, and libc16 has no freopen(): once fclose()d they stay
 * closed. Perl's own code writes to them directly, warn() and die()
 * through fprintf(stderr, ...) and open(FH, ">-") through stdout, so
 * when do_open() closed them to reopen STDOUT or STDERR, and took a new
 * stream for the handle, a message after open(STDERR, ">&STDOUT") went
 * to a closed stream and was lost. (Open Watcom's runtime gives the new
 * stream the closed one's slot, so the development build worked by
 * accident.)
 *
 * So in the runtime build Perl never closes these two streams
 * (patch 0015). To reopen one, do_open() opens the target as usual and
 * p16_stdredir() moves the standard stream's own DOS handle, 1 or 2, to
 * it with dup2(), which is how a DOS program redirects its standard
 * output (libc16's docs/spec/io.md): the stream now writes to the
 * target, in the target handle's text or binary mode, and so does a
 * child that inherits the handle. close(STDOUT) and close(STDERR)
 * close only the handle, with p16_stdclose().
 */

#include <stdio.h>
#include <errno.h>
#include <io.h>
#include "stdredir.h"

/*
 * Make std (stdout or stderr) write to what fp refers to, and close fp.
 * What std has pending is written first, to its old target. 0, or -1
 * with errno, std unchanged; fp is closed either way.
 */
int
p16_stdredir(FILE *std, FILE *fp)
{
    int fd, e;

    if (fflush(std) == EOF)
	goto fail;
    /* a copy first: fp may be on std's own handle, which fclose closes */
    fd = dup(fileno(fp));
    if (fd < 0)
	goto fail;
    (void)fclose(fp);
    if (dup2(fd, fileno(std)) != 0) {
	e = errno;
	(void)close(fd);
	errno = e;
	return -1;
    }
    (void)close(fd);
    clearerr(std);
    return 0;

fail:
    e = errno;
    (void)fclose(fp);
    errno = e;
    return -1;
}

/*
 * close(STDOUT) or close(STDERR): write what std has pending and close
 * its handle, but keep the stream, so that p16_stdredir() can point it
 * somewhere again. 0, or EOF with errno if either fails.
 */
int
p16_stdclose(FILE *std)
{
    int r = fflush(std);

    if (close(fileno(std)) != 0)
	r = EOF;
    return r;
}
