# run: WFAIL PERL BUFFLUSH.PL
# a failed flush stops the operation that needed it (#31): WFAIL.EXE fails the first write of output starting with "~" (EACCES) and lets the second, at close, through; syswrite then writes nothing, binmode leaves the mode, and a dup makes no handle, each with $! from the write; the same without "~" for control
sub show {
    local($f) = @_;
    open(R, $f) || return "$f: $!";
    binmode(R);
    local($s) = join('', <R>);
    close(R);
    $s =~ s/\r/\\r/g;
    $s =~ s/\n/\\n/g;
    $s;
}
sub closed {
    print "close: ", (close(F) ? "ok" : "failed: $!"), "\n";
}

foreach $m ('~', '') {
    print "with \"$m\":\n";

    open(F, ">SYSW.TMP") || die "SYSW.TMP: $!\n";
    print F $m, "pending\n";
    $! = 0;
    $r = syswrite(F, "raw\n", 4);
    print "syswrite: ", (defined($r) ? $r : "undef ($!)"), "\n";
    &closed;
    print "SYSW.TMP: ", &show("SYSW.TMP"), "\n";

    open(F, ">BINM.TMP") || die "BINM.TMP: $!\n";
    print F $m, "a\n";
    $! = 0;
    print "binmode: ", (binmode(F) ? "yes" : "no ($!)"), "\n";
    print F "b\n";
    &closed;
    print "BINM.TMP: ", &show("BINM.TMP"), "\n";

    open(F, ">DUP.TMP") || die "DUP.TMP: $!\n";
    print F $m, "x\n";
    $! = 0;
    print "dup: ", (open(D, ">&F") ? "ok" : "failed ($!)"), "\n";
    $fd = fileno(D);
    print "D: ", (defined($fd) ? "open" : "not open"), "\n";
    print D "y\n";
    close(D);
    &closed;
    print "DUP.TMP: ", &show("DUP.TMP"), "\n";
}
