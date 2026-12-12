perl16 @VERSION@: Perl 3.044 for 16-bit DOS
==============================================

perl16 is Perl 3.044, Larry Wall's Perl from January 1991, built as a
real-mode DOS program for an 8086 or 8088 PC or better, with DOS 3.0 or
later. It needs no DOS extender and no 8087.

  https://github.com/gr-dos/perl16


Installing
----------

Copy the PERL16 directory anywhere, on any drive, for example to
C:\PERL16, and put that directory on PATH if you like:

    C:\PERL16\PERL.EXE      the interpreter
    C:\PERL16\LIB\          Perl 3.044's library files

Nothing needs to be set in the environment. Perl finds LIB beside
PERL.EXE wherever it is. Then:

    PERL -v                 says which perl16 this is
    PERL SCRIPT.PL          runs a script
    PERL -e "print 1+1;"    runs a one-line script

DOS.TXT says what to expect on DOS: memory, @INC, files, processes,
what isn't available, and known problems.


Library files
-------------

LIB holds Perl 3.044's library, except syslog.pl and nsyslog.pl, which
need sockets that DOS doesn't have. importenv.pl is IMPORTEN.PL, its
name cut to DOS's 8.3; require 'importenv.pl' still finds it, since DOS
cuts the name the same way. perldb.pl is the debugger (perl -d): it
works, with its commands from the keyboard or a file, but isn't yet
adapted to DOS (gr-dos/perl16#41).


Files
-----

    PERL.EXE     the interpreter
    LIB\         Perl 3.044's library
    README.TXT   this file
    DOS.TXT      Perl 3 on DOS: what to expect
    COPYING      the GNU General Public License, version 1
    PERL.TXT     Perl 3.044's README, with its copyright and license
    LIBC16.TXT   libc16's license (MIT)
    LIBK16.TXT   libkitchen16's license (MIT)


License and source
------------------

Perl is Copyright (c) 1989, 1990, Larry Wall; the MS-DOS port is
Copyright (c) 1989, 1990, Diomidis Spinellis. Perl, and perl16's own
changes to it, may be copied and distributed under the terms of the
GNU General Public License, version 1 or (at your option) any later
version, in COPYING.

PERL.EXE also contains parts of libc16 and libkitchen16, which are under
the MIT license, in LIBC16.TXT and LIBK16.TXT.

There is no warranty: see COPYING.

All of the source of this PERL.EXE, Perl's, perl16's, libc16's and
libkitchen16's, is in perl16-@VERSION@-src.zip, published with this
package in the same release:

  https://github.com/gr-dos/perl16/releases/tag/v@VERSION@
