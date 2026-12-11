# a number as text is what sprintf("%.20g") gives it: whole numbers, which the runtime build writes without floating-point formatting, at and beyond long's range and 16 bits, and the values it leaves to sprintf (fractions, -0, infinities, NaNs); "$x" and sprintf each format the number again
open(STDERR, ">&STDOUT");
sub check {
    local($x, $show) = @_;
    local($s) = "" . $x;
    local($f) = sprintf("%.20g", $x);
    $n++;
    if ($s ne $f) {
	print "differs: \"$s\" from \"$f\"\n";
	$bad++;
    }
    print "$s\n" if $show;
}
$zero = 0; $m1 = -1;
foreach $x (0, 1, -1, 9, 10, -10, 99, 100, 65535, 65536, 65537, -65535,
    -65536, -65537, 99999, 100000, 1234567, 2147483646, 2147483647,
    -2147483647, 2147483648, -2147483648, 4294967295, 4294967296,
    123456789012, 1e15, -1e15) {
    &check($x, 1);
}
$p = 1;
for ($i = 0; $i < 40; $i++) {
    &check($p - 1); &check($p); &check($p + 1); &check(-$p);
    $p *= 2;
}
$p = 1;
for ($i = 0; $i < 18; $i++) {
    &check($p - 1); &check($p); &check(-$p - 1);
    $p *= 10;
}
for ($i = -3000; $i <= 3000; $i += 7) { &check($i); }
foreach $x (0.5, -2.25, 1/3, 2147483647.5, -2147483647.5, 1e-5, 1e300) {
    &check($x);
}
$nz = $zero * $m1;
&check($nz);
$inf = 1e308 * 10;
&check($inf); &check(-$inf); &check($inf - $inf);
$i = 41; $i++; $j = $i * 2 - 4;
print "after ++ and arithmetic: $i $j\n";
print "$n values, ", ($bad ? "$bad differ" : "all as %.20g"), "\n";
