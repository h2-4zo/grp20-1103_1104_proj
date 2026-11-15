set terminal pngcairo size 1400,800
set output './files/signals.png'
set title 'Group 20 SMA Crossover Signals'
set xlabel 'Trade Number'
set ylabel 'Price (USDT)'
set grid
set key outside
set xrange [4:20]
set format y '%.1f'
set autoscale y
plot './files/signals.dat' using 1:($2>0?$2:1/0) with lines title 'Price', \
'' using 1:($3>0?$3:1/0) with lines title 'SMA 35', \
'' using 1:($4>0?$4:1/0) with lines title 'SMA 200', \
'' using 1:($5==1?$2:1/0) with points pt 9 ps 1.5 lc rgb 'green' title 'BUY', \
'' using 1:($5==-1?$2:1/0) with points pt 11 ps 1.5 lc rgb 'red' title 'SELL'
