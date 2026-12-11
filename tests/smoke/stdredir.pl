# status: 255
# STDERR and STDOUT reopened: warn and die reach STDERR's new file, a closed STDERR can be opened again, and ">-" and a child's output follow STDOUT; the runtime build lost warn and die after open(STDERR, ">&STDOUT")
$| = 1;
open(SAVEERR, ">&STDERR") || die "dup STDERR: $!\n";
open(STDERR, ">&STDOUT") || die "STDERR to STDOUT: $!\n";
warn "warn to STDOUT\n";
print STDERR "print STDERR to STDOUT\n";
open(STDERR, ">ERR.TMP") || die "ERR.TMP: $!\n";
warn "warn to ERR.TMP\n";
print "close: ", (close(STDERR) ? "ok" : "failed: $!"), "\n";
warn "warn to a closed STDERR\n";
open(STDERR, ">>ERR.TMP") || die "ERR.TMP again: $!\n";
warn "warn appended\n";
open(STDERR, ">&SAVEERR") || die "STDERR back: $!\n";
open(F, "ERR.TMP") || die "ERR.TMP: $!\n";
while (<F>) { print "ERR.TMP: $_"; }
close(F);

open(SAVEOUT, ">&STDOUT") || die "dup STDOUT: $!\n";
open(STDOUT, ">OUT.TMP") || die "OUT.TMP: $!\n";
print "print to OUT.TMP\n";
open(DASH, ">-") || die ">-: $!\n";
select(DASH); $| = 1; select(STDOUT);
print DASH "print through >-\n";
close(DASH);
system("echo a child's output");
close(STDOUT);
open(STDOUT, ">&SAVEOUT") || die "STDOUT back: $!\n";
open(F, "OUT.TMP") || die "OUT.TMP: $!\n";
while (<F>) { print "OUT.TMP: $_"; }
close(F);

open(STDERR, ">&STDOUT") || die "STDERR to STDOUT: $!\n";
$! = 0;
die "die to STDOUT\n";
