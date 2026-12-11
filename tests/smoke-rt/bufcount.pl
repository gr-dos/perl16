# run: WCOUNT PERL BUFCOUNT.PL
# DOS writes with buffered output (#31), counted by WCOUNT.EXE: 2,000 lines of four items to a file (scripts/bench's print workload, 8,000 writes unbuffered) in 96 writes of 512 bytes; 50 lines with $| set, a write each, and 50 without, one write at close; 100 lines to STDOUT, a file here, in 2 writes, and WCOUNT's own line
open(F, ">COUNT.TMP") || die "COUNT.TMP: $!\n";
for ($i = 0; $i < 2000; $i++) { print F "line ", $i, " of the output", "\n"; }
close(F);
open(G, ">FLUSH.TMP") || die "FLUSH.TMP: $!\n";
select(G);
$| = 1;
for ($i = 0; $i < 50; $i++) { print G "flushed\n"; }
$| = 0;
for ($i = 0; $i < 50; $i++) { print G "buffered\n"; }
close(G);
select(STDOUT);
for ($i = 0; $i < 100; $i++) { print "out ", $i, "\n"; }
print "COUNT.TMP ", -s "COUNT.TMP", " bytes, FLUSH.TMP ", -s "FLUSH.TMP", "\n";
