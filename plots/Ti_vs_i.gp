set terminal postscript eps enhanced colour size 15cm,10cm "Times-Roman" 16
set output 'Ti_vs_i.eps'

set grid
set xlabel 'i'
set ylabel 'T_i, ms'
set xrange [1:50]
set key off

stats 'precise.dat' using 2 nooutput
set yrange [STATS_min-0.05 : STATS_max+0.05]

plot 'precise.dat' using 1:2 with linespoints pt 6 ps 0.7