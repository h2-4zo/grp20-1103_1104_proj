# Usage: gnuplot plot_money_lost.gp
# Needs rival_v0.dat and rival_fast.dat (written by the two programs, same folder).
# `paste` joins them line by line: columns 1-3 = Version 0, columns 4-6 = fastest
# (R_us, pnl, signals_won in each).

set terminal png size 1000,700 noenhanced
set output 'money_lost.png'
set datafile commentschars '#'
set logscale x
set grid
set key box opaque font ',11'

set multiplot layout 2,1 title 'Rival bot: effect of speed'

set key bottom right
set title 'P&L of each version against the rival'
set xlabel 'Rival reaction time R (us, log scale)'
set ylabel 'P&L (USDT)'
plot '< paste rival_V0_RACE.dat rival_FAST_RACE.dat' using 1:2 with linespoints title 'Version 0', \
     '' using 4:5 with linespoints title 'Fastest version'

set key top right
set title 'Money lost to slow code = P&L(fastest) - P&L(Version 0)'
set xlabel 'Rival reaction time R (us, log scale)'
set ylabel 'Money lost (USDT)'
plot '< paste rival_V0_RACE.dat rival_FAST_RACE.dat' using 1:($5-$2) with linespoints title 'money lost'

unset multiplot
