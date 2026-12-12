# M4: the release gate and checklist

What must be true before any perl16 binary is published (DESIGN.md,
section 8; issue #28), how perl16 checks it, and what is still open. No
release candidate or binary may be published until every item in
section 2 is done and `make release-check` passes on the exact build to
be published.

## 1. `make release-check`

`scripts/release-check PERL.EXE perl.map OBJECT...` runs every check.
It fails if any one fails:

1. **The pinned archives.**
   - `build/libc16.zip` and `build/libkitchen16.zip` must have the
     SHA-256 pinned in `scripts/fetch-libc16` and
     `scripts/fetch-libkitchen16`.
   - The unpacked files that the link and the checks read must be the
     archive's byte for byte: the large-model library, `VERSION`,
     `LICENSE`, `docs/LICENSE-PROVENANCE.md` and `docs/AUDIT.txt`.
2. **`scripts/check-link`.** Every module in the map must come from
   perl16's objects, `LIBC16L.LIB` or `LIBK16L.LIB`. No other library
   may be used, and no object may carry a default-library record. This
   is an independent check, kept as it is (M3-REPORT.md, section 3).
3. **`scripts/check-provenance --release`.** Every linked library
   module must be named by a row of its library's Modules table, and
   every row naming it must record an approved human review (section
   3). A module documented only in prose, one with review pending, or
   one missing altogether fails.
4. **No Open Watcom text in `PERL.EXE`.** No `Open Watcom`, `Watcom` or
   `Sybase` string may appear. The development build carries Open
   Watcom's copyright notice; the runtime build has none.
5. **The map is `PERL.EXE`'s.**

Tests:
- `tests/provenance/run` (12 cases, run by `make test`) exercises check
  3's checker with passing and deliberately failing records.
- `tests/link/run` (6 cases) does the same for check 2.
- Against the development build, `release-check` also fails checks 2
  and 4.
- A provenance file changed from the archive's fails check 1.

The build and `make test` don't run `release-check`, so a local
build stays usable while a review is outstanding. CI runs it in the
`test` job as a required step, since it passes with libc16 0.22 and
libkitchen16 0.03 (it was report-only until then). So a change that
links a library module whose review isn't in the pinned release fails
CI until the library records the review, releases, and perl16 pins
that release (section 6). A release workflow, when there is one, must
run it too.

**It passes** with libc16 0.22 and libkitchen16 0.03, whose
records approve every row that names one of the 108 libc16 and 36
libkitchen16 modules `PERL.EXE` links (M4-PROVENANCE-REVIEW.md). Until
then it failed, as it should, only on check 3.

## 2. #28's items

| Item | State | Who |
|---|---|---|
| Rows for libc16's `systeme` and `envblock` | done: row 44 (gr-dos/libc16#65), in libc16 0.22 | libc16 |
| Human review of each linked libc16 module, recorded in libc16's provenance file | done: all 28 rows approved (gr-dos/libc16#64, #66, #67), in libc16 0.22 | **human reviewer**, in libc16 |
| The same for libkitchen16 | done: all 5 rows approved (gr-dos/libkitchen16#10, #11), in libkitchen16 0.03 | **human reviewer**, in libkitchen16 |
| MIT notices, third-party attribution, compatibility with Perl 3.044 | analysed in section 4. Decided: perl16 is GPL-1.0-or-later, and each release carries all its source as a zip. The package must carry the notices and source of section 5 | done: section 4 reviewed and approved by Graham Ollis, 2026-12-11 |
| The release gate: a row and a recorded review for every linked member, failing, not warning | done: `check-provenance --release`, `make release-check` | perl16 (this branch) |
| `check-link` kept, and the checker exercised with passing and failing fixtures | done: `tests/link/run`, `tests/provenance/run` | perl16 (this branch) |
| Rerun against the exact pinned archives; a new pin's SHA-256 recorded and verified | done for libc16 0.22 and libkitchen16 0.03 (check 1); to be rerun after each re-pin (section 6) | perl16, at each re-pin |
| The evidence and remaining constraints in an M4 report or checklist | this file and M4-PROVENANCE-REVIEW.md | perl16 (this branch) |

## 3. How a review is recorded

`check-provenance` reads a row of a library's Modules table as
reviewed when:
- the table has a column headed **Review** (or **Human review**);
- the row's cell in it begins `approved by NAME, YYYY-MM-DD`;
- none of the row's columns still says "human review pending".

Free text such as "as above", or a date without a name, doesn't count.
A member counts as reviewed only when every row naming it is approved:
its own row and every row that changes it.

Both libraries adopted the Review column for these reviews (libc16
0.22, libkitchen16 0.03). If either changes the form, `read_provenance`
in `scripts/check-provenance` and the fixtures in `tests/provenance`
change with it.

## 4. Licenses and notices

**This is an analysis for review, not a legal determination**
(DESIGN.md, section 8).

| Component in `PERL.EXE` | License | What it asks of a binary distribution |
|---|---|---|
| Perl 3.044, Larry Wall; the MS-DOS port, Diomidis Spinellis | GPL-1.0-or-later (`README`, `Copying`) | the copyright notices and the GPL text with the binary (GPL v1, sections 1 and 3); the complete corresponding source, or a written offer valid for three years (section 3a or 3b) |
| perl16's patches, `msdos/` and build | GPL-1.0-or-later, as Perl (README.md, `COPYING`) | the same as Perl's |
| libc16 0.22 | MIT, "Copyright (c) 2026 Graham Ollis" (`LICENSE`) | the copyright and permission notice in all copies or substantial portions; MIT is compatible with the GPL |
| libkitchen16 0.03 | MIT, same notice | the same |
| the parser, `perl.c` from Bison 3.8.2 | the grammar's terms, by Bison's skeleton exception (M0-AUDIT.md, section 3) | nothing beyond Perl's |

**Findings:**
- **The libraries' source counts as corresponding source.** GPL v1
  section 3 defines the complete source of an executable as "all the
  source code for all modules it contains". Its exception is for
  standard libraries that accompany the operating system, and libc16
  and libkitchen16 don't. So the source offered with a binary includes
  both libraries' source at the pinned releases, not only Perl's and
  perl16's. MIT allows that.
- **No third-party code is recorded in a linked module.** Both records
  name their sources as specs, public standards and documentation, and
  their own experiments.
  - libkitchen16's `model.inc` is copied from libc16 (MIT, same
    holder). It is an include file, not a member.
  - Tools whose licenses differ are build or test tools only: Open
    Watcom (Sybase Open Watcom Public License), JWasm and DOSBox-X
    (GPL-2.0).
  - Open Watcom's translator comment is in the libraries' C objects but
    not in linked programs (libc16's record). Check 4 confirms that
    `PERL.EXE` has no Open Watcom text.
- **AI authorship.** Both records state that material generated purely
  by an AI may not be protected by copyright, and that nothing in them
  restricts redistribution of it. That doesn't restrict distribution
  under the GPL, but the reviewer should confirm that reading.
- **The standard-library exception doesn't help a perl16 release.**
  GPL v1 section 3 excuses "standard libraries that accompany the
  operating system on which the executable file runs". A GR-DOS that
  ships libc16 (and libkitchen16) as its standard libraries might rely
  on it for a `PERL.EXE` it distributes. But perl16 runs on MS-DOS and
  FreeDOS too, which don't include them. And GPL v2's version of the
  exception, which "or later" lets a distributor choose, excludes a
  component that "itself accompanies the executable". The libraries'
  source is MIT and published at every tag, so every release includes
  it instead (decision 2).
- **Perl's README note.** Perl's README gives Larry Wall's
  interpretation that scripts and certain linked object code don't fall
  under the GPL. It doesn't change what a binary of the interpreter
  itself needs.

**Decisions:**
1. perl16's own license: **GPL-1.0-or-later**, as Perl's (decided
   2026-12-11; README.md, `COPYING`). It covers the patches, `msdos/`,
   the build, scripts and tests.
2. How the source is provided: **in the release** (GPL v1 3a). Each
   release carries all of its source as one zip (section 5): Perl's,
   perl16's and both libraries'. GPL v1 asks that the source
   "accompany" the binary. A zip in the same release does that for
   anyone who downloads both, and GPL v2's "equivalent access" from
   the same place covers it explicitly. To meet v1's wording alone, put
   the source zip inside the binary package too.
3. Whether the analysis above is right: **reviewed** (below).

Reviewed: approved by Graham Ollis, 2026-12-11. The review checked
each claim above against the text it cites: Perl's `README` and
`COPYING` (GPL v1), the libraries' `LICENSE` and
`LICENSE-PROVENANCE.md`, M0-AUDIT.md section 3 for the parser, and
`make release-check` for the absence of Open Watcom text.

## 5. The package

`make dist` (`scripts/make-dist`) builds a release's two zips in
`build/dist`, each with a `.sha256` in `sha256sum`'s format. They are the
same bytes every time from the same commit: their entries are sorted,
and every file has the commit's time, in UTC. VERSION (`VERSION`) names
them, and `perl -v` shows it (#40).

**`perl16-VERSION-dos.zip`, the binary package**, is one directory,
`PERL16`, to copy anywhere (`docs/DOS.md`, "Installing"):
- `PERL.EXE`, the runtime build. The release workflow runs `make
  release-check` on that build;
- `LIB\`, Perl 3.044's `lib/` in upper-case 8.3 names, except:
  - `syslog.pl` and `nsyslog.pl` are left out. They need sockets, which
    perl16 doesn't have, and `syslog.ph`, which Unix's `h2ph` makes;
  - `importenv.pl` is `IMPORTEN.PL`. `require 'importenv.pl'` still
    finds it, since DOS cuts each part of a name to 8.3 (#40);
  - `perldb.pl` is in, though not yet adapted to DOS (#41);
- `README.TXT` (`dist/README.TXT`): what perl16 is, installing, the
  files, the licenses, and where the source is;
- `DOS.TXT`, `docs/DOS.md`;
- the notices of section 4: `COPYING`, GPL v1; `PERL.TXT`, Perl's
  `README`; `LIBC16.TXT` and `LIBK16.TXT`, the libraries' `LICENSE`.

The text files have CR LF line ends; `PERL.EXE` and `LIB` are unchanged.

**`perl16-VERSION-src.zip`, all of the corresponding source** (section
4, decision 2), is one directory, `perl16-VERSION`:
- this repository's tracked files at the release's commit: `patches/`,
  `msdos/`, the Makefile, `scripts/`, `tests/`, the docs, `COPYING`;
- Perl 3.044, tag `perl-3.044`, in `build/upstream/perl-3.044`;
- the pinned libc16 and libkitchen16 release zips, as `build/libc16.zip`
  and `build/libkitchen16.zip`;
- their source archives, `-src.tar.gz`, at the pinned tags, in
  `build/lib-src` (`scripts/fetch-lib-src`, which checks them against
  the SHA-256 the releases publish).

Those are the places `make` looks, and the fetch scripts check what's
there before downloading, so `make` in that directory builds the same
`PERL.EXE` with no network (README.md, "Building from the source zip").
Open Watcom, a build tool, isn't in the zip.

`make dist` refuses a working tree with changes to tracked files, so the
source zip is the source of what was built. It refuses libraries other
than the pinned releases, which are what the source zip carries.

`make test-dist` checks both zips:
- `tests/run-package` checks the binary package's file list and line
  ends. It then installs the package under DOSBox-X and runs it through
  `PATH`: `perl -v`, `require` of `LIB` files (`importenv.pl` among
  them), and `perl -d` with its commands from a file;
- `tests/dist-offline` builds `PERL.EXE` from the source zip alone, with
  every download URL pointed nowhere, and checks it is the same bytes.

The release workflow (`.github/workflows/release.yml`, #40) runs on each
merge to `main` whose `VERSION` has no tag yet. It runs `make`, `make
test`, `make test-t`, `make release-check` and `make test-dist`, and
publishes nothing if any of them fails. Otherwise it tags the commit
`v<VERSION>` and publishes both zips and their `.sha256` (README.md,
"Releasing"). Release 0.01 is tested under emulation only; fixes from
#29's tests on real DOS and hardware go into 0.02.

## 6. Re-pinning after a provenance correction

A library correction, such as libc16's new rows or a Review column,
needs a new library release. perl16 then:
1. Sets `version` and `sha256` in `scripts/fetch-libc16` or
   `scripts/fetch-libkitchen16` to the release's published `.sha256`
   asset (libc16's `docs/CONSUMERS.md`, "Using libc16").
2. Runs `make`, `make test` and `make test-t`.
3. Runs `make release-check`. Check 1 verifies the archive against the
   new pin and reads the provenance from that archive.
4. Runs `make provenance-worksheet` to refresh M4-PROVENANCE-REVIEW.md,
   and records the new SHA-256 in docs/PROVENANCE.md.

Today's pins:
- libc16 0.22:
  `d2611e95ebf7a3f4f781fc9f324bf7de077edd24f62b8f34f45972ade74852ae`
- libkitchen16 0.03:
  `6582f38ca7208521f4e72744c4928e44fcb581e1b16597d362293ed23696a257`
