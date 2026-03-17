set terminal postscript eps enhanced colour size 15cm,10cm "Times-Roman" 16
set output 'hist.eps'

set grid
set xlabel 'T, ms'
set ylabel 'Delta n'
set key off

binwidth = 0.1
start = 272.8
bin(x,w) = w*floor((x-start)/w) + start + w/2.0

set boxwidth binwidth
set style fill solid 0.5

set xrange [272.8:274.1]

plot 'precise.dat' using (bin($2,binwidth)):(1.0) smooth freq with boxes