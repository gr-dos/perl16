# buffered output (#31): files written and appended through buffers, and output in order at each point where Perl or libc16 writes what is pending: system, backticks, a write pipe, syswrite, binmode, a duplicated handle and $|
open(STDERR, ">&STDOUT");

# a file of many buffers, written, then appended to
open(F, ">BUF.TMP") || die "BUF.TMP: $!\n";
for ($i = 0; $i < 1500; $i++) { print F "line ", $i, " of ", "1500\n"; }
close(F) || die "close: $!\n";
open(F, ">>BUF.TMP") || die "BUF.TMP: $!\n";
for ($i = 0; $i < 300; $i++) { print F "appended ", $i, "\n"; }
close(F) || die "close: $!\n";
open(F, "BUF.TMP") || die "BUF.TMP: $!\n";
$n = $bytes = 0;
while (<F>) { $n++; $bytes += length($_); $last = $_; }
close(F);
print "$n lines, $bytes bytes, ", -s "BUF.TMP", " on disk, last: $last";

# a child writes after what Perl has pending
print "before system\n";
system("echo from the child");
print "after system\n";
print "before backticks\n";
$x = `echo captured`;
print "got $x";

# a child reads a file Perl wrote
open(F, ">KID.TMP") || die "KID.TMP: $!\n";
print F "read by the child\n";
close(F);
system("type KID.TMP");

# a write pipe: its file is complete before the command reads it
open(P, "|CATTST") || die "pipe: $!\n";
for ($i = 0; $i < 100; $i++) { print P "piped ", $i, "\n"; }
print "before close\n";
close(P);
print "after close\n";

# syswrite writes STDOUT's pending output first
print "sys";
syswrite(STDOUT, "write", 5);
print "call\n";

# binmode: what was written before it keeps text mode's CR LF
open(B, ">BIN.TMP") || die "BIN.TMP: $!\n";
print B "text\n";
binmode(B);
print B "raw\n";
close(B);
print "binmode: ", -s "BIN.TMP", " bytes\n";

# a duplicated handle writes after what was pending
print "before dup\n";
open(SAVE, ">&STDOUT") || die "dup: $!\n";
print SAVE "through the copy\n";
close(SAVE);
print "after dup\n";

# STDERR is unbuffered: with $| set on STDOUT the two keep their order
$| = 1;
print "out 1\n";
print STDERR "err 1\n";
print "out 2\n";
$| = 0;
# without it STDERR's output overtakes STDOUT's pending output, as Perl
# documents for open (perl.man.2: set $| on both)
print "out 3\n";
print STDERR "err 2\n";
print "out 4\n";
