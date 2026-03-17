set terminal postscript eps enhanced colour size 15cm,10cm "Times-Roman" 16
set output 'dist.eps'

set grid
set xlabel 'T, ms'
set ylabel 'delta_n'
set key off

n = 50.0
binwidth = 0.1
start = 272.8
bin(x,w) = w*floor((x-start)/w) + start + w/2.0

set xrange [272.8:274.1]

plot 'precise.dat' using (bin($2,binwidth)):(1.0/n) smooth freq with linespoints pt 6 ps 0.7