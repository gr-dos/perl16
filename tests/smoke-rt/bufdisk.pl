# floppy: A
# a full disk (#31): a buffered print fails with ENOSPC when DOS can't take a buffer, close reports it, and system runs no child while a stream can't be written; once that stream is closed, it does
open(F, ">A:\\FULL.TMP") || die "open: $!\n";
for ($i = 0; $i < 6000; $i++) {
    last unless print F "0123456789abcdef0123456789abcdef\n";
}
print "print failed ", ($i > 4000 ? "once the disk was full" : "after $i lines"),
    ": $!\n";
print "close: ", (close(F) ? "ok" : "failed: $!"), "\n";
print "size ", -s "A:\\FULL.TMP", "\n";
open(G, ">A:\\MORE.TMP") || print "open: $!\n";
print G "pending\n";
$r = system("echo not run");
print "system: $r ($!)\n";
print "close: ", (close(G) ? "ok" : "failed: $!"), "\n";
$r = system("echo run");
print "system: $r\n";
