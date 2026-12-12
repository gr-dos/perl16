# perl16

Perl 3.044 for 16-bit real-mode MS-DOS (8086/8088, DOS 3.0 or later, no
DOS extender), built with Open Watcom on Linux. The plan is in
[`docs/DESIGN.md`](docs/DESIGN.md). The milestone reports are:

- [`docs/M0-AUDIT.md`](docs/M0-AUDIT.md): source and build audit.
- [`docs/M1-REPORT.md`](docs/M1-REPORT.md): the exploratory 8086 build;
  size, memory, speed and the stack.
- [`docs/M2-REPORT.md`](docs/M2-REPORT.md): core functionality and
  relocation.
- [`docs/M3-RUNTIME-AUDIT.md`](docs/M3-RUNTIME-AUDIT.md): M3.1, what the
  interpreter needs from a runtime against libc16, who provides each
  piece, and the `libkitchen16` decision; and M3.4's runtime build,
  step by step.
- [`docs/M3-REPORT.md`](docs/M3-REPORT.md): the runtime migration's
  result; size, memory, speed, the link checks, and what is left for
  M4.
- [`docs/M4-RELEASE.md`](docs/M4-RELEASE.md): the release gate
  (`make release-check`), the license and notice analysis, and what
  must be done before a release;
  [`docs/M4-PROVENANCE-REVIEW.md`](docs/M4-PROVENANCE-REVIEW.md), the
  human review of the libraries' provenance that it checks.

[`docs/DOS.md`](docs/DOS.md) describes how `PERL.EXE` behaves on DOS:
installing it, `@INC`, `-e`, limits, and what DOS can't do.

**Status: M3 (runtime migration): the runtime build is the default.**
`make` builds `PERL.EXE` with libc16 and libkitchen16, independently
written runtimes, and no Open Watcom runtime code: the link fails if
any gets in (`scripts/check-link`). It runs from any directory on any
drive and finds its `LIB` directory itself. It reports stack overflow
instead of crashing, and passes its smoke, installation and Perl 3
regression tests on an emulated 8086. Tests on physical hardware and
the human review of the libraries' provenance records remain
(docs/M3-REPORT.md, section 7). The first release, 0.01, is tested
under emulation only; fixes from testing on real DOS and hardware (#29)
go into 0.02 (#40). The M2 development build, linked with Open
Watcom's runtime, is still there for comparison (`make dev`), and must
never be published.

## Building

You need: `make`, `git`, `curl`, `unzip`, `zip`, `xz`, `patch`, GNU Bison 3.8.2
(the parser is pinned to it; `make BISON=...` selects another binary),
Perl 5.36 or later and, for the tests, `dosbox-x`.

    make            # build/rt/PERL.EXE, with libc16 and libkitchen16, and
                    # the link checks
    make test       # smoke and installation tests under DOSBox-X, emulated 8086
    make test-t     # Perl 3.044's own t/ suite, against tests/t-baseline.txt
    make dev        # build/dev/PERL.EXE, the M2 development build, with
                    # Open Watcom's runtime (never to be published)
    make test-dev   # its smoke and installation tests
    make test-t-dev # the t/ suite under it
    make release-check  # the release gate: pinned archives, link and
                        # provenance review (docs/M4-RELEASE.md)
    make dist       # the release's binary package and source zip, in
                    # build/dist (docs/M4-RELEASE.md, section 5)
    make test-dist  # the binary package installed and run under DOSBox-X,
                    # and PERL.EXE rebuilt offline from the source zip
    make variants   # the M1 experimental builds, in build/var
    make measure    # the M1 stack and memory measurements
    make audit      # what the interpreter needs from a C runtime, with
                    # Open Watcom's headers, and with libc16's and libkitchen16's
    make clean

`make` fetches and checks everything else:

- tag `perl-3.044` of the Perl repository (`scripts/fetch-upstream`)
- the pinned libc16 release (`scripts/fetch-libc16`, 0.22)
- the pinned libkitchen16 release (`scripts/fetch-libkitchen16`, 0.03),
  floating point, formatting and `<math.h>`
- the Open Watcom snapshot that libc16 names (libkitchen16 must name the
  same one)

It then applies `patches/` and generates the parser, which it checks
against `upstream/parser.sha256`.
[`docs/PROVENANCE.md`](docs/PROVENANCE.md) lists every input and change.

### Building from the source zip

A release's `perl16-VERSION-src.zip` holds all of the source of its
`PERL.EXE`: this repository at the release's tag, and what `make` would
fetch, where it looks for it: Perl 3.044 in `build/upstream`, the
libc16 and libkitchen16 release zips in `build`, and the libraries'
source archives in `build/lib-src`. So `make` builds the same
`PERL.EXE` with no network:

    unzip -DD perl16-VERSION-src.zip    # -DD: files get the current time
    cd perl16-VERSION
    make

`-DD` matters west of UTC: the zip's times are the commit's, in UTC,
and `make` warns about files from the future. Only Open Watcom is
fetched, since it's a build tool and not in the zip. To build offline,
put the snapshot libc16 names (`build/libc16/tools/fetch-watcom`) in
`build/tools/ow-snapshot.tar.xz` first. Bison 3.8.2 is needed as above.

### Releasing

`VERSION` is perl16's version, DOS style (0.01, 0.02, ...), as in
gr-dos's other projects: `perl -v` shows it after Perl's own banner.
Changing it means changing `tests/smoke/version.out` too.

When a pull request that changes `VERSION` is merged to `main`, the
release workflow (`.github/workflows/release.yml`) builds and tests the
merge commit, checks the release gate, and builds and checks the two
zips (`make test-dist`). Only if all of that passes does it tag the
commit `v<VERSION>` and publish a GitHub release with both zips and
their `.sha256`. A push to `main` whose `VERSION` is already tagged
publishes nothing. Running the workflow by hand on `main` does the same
check, which retries a release that failed before its tag was made. If
publishing itself fails partway, delete the release and its tag, then
run it by hand.

## License

Perl 3.044 is distributed under the GNU General Public License, version 1
or later; see its `README` and `Copying`, fetched into
`build/upstream/perl-3.044`. perl16's own files (`patches/`, `msdos/`,
the build, scripts and tests) are under the same license: you can
redistribute them and/or modify them under the terms of the GNU General
Public License as published by the Free Software Foundation, either
version 1 or (at your option) any later version. `COPYING` is version 1,
copied from Perl's `Copying`.

libc16 and libkitchen16, which `PERL.EXE` links, are MIT-licensed
(`build/libc16/LICENSE`, `build/libkitchen16/LICENSE`). A release of
`PERL.EXE` comes with all of its source in a zip: Perl's, perl16's and
both libraries' (docs/M4-RELEASE.md, sections 4 and 5).
