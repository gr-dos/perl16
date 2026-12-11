# status: 255
# die writes what STDOUT has pending, a partial line included, before it exits (#31); its message goes to standard error, which isn't captured here
print "a line\n";
print "a partial line";
$! = 0;
die "gone\n";
