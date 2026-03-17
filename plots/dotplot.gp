set terminal postscript eps enhanced colour size 15cm,6cm "Times-Roman" 16
set output 'dotplot.eps'

set grid
set xlabel 'T, ms'
unset ylabel
unset ytics
set yrange [-1:1]
set key off

Tmin = 272.891
Tmax = 274.019
set xrange [Tmin-0.05 : Tmax+0.05]

set label 1 sprintf("T_{min}=%.3f ms, T_{max}=%.3f ms", Tmin, Tmax) at graph 0.02, 0.90

plot 'precise.dat' using 2:(0) with points pt 7 ps 0.6