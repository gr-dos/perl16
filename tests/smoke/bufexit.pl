# status: 3
# exit writes what STDOUT has pending, a partial line included: STDOUT is buffered in both builds (#31)
print "a line\n";
print "a partial line";
exit 3;
