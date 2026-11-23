#!/bin/bash
# Usage:  bash run_rival.sh <laptop|pi>          -> build, run 5 times, show money lost per run
#         bash run_rival.sh <laptop|pi> <N>      -> use run N (the median) for tables and graph
# On the Pi pin the core:  PIN="taskset -c 3" bash run_rival.sh pi
DEV=$1
N=$2

if [ -z "$N" ]; then
  gcc -o version0 version0.c rivalbot.c ../trade_io.c -lm
  gcc -O2 -o fastest fastestversion.c rivalbot.c open_trades_fp.c -lm
  mkdir -p runs_$DEV
  for i in 1 2 3 4 5; do
    $PIN ./version0 > runs_$DEV/v0_run$i.txt
    cp rival_v0.dat runs_$DEV/rival_v0_run$i.dat
    $PIN ./fastest > runs_$DEV/fast_run$i.txt
    cp rival_fast.dat runs_$DEV/rival_fast_run$i.dat
  done
  grep -H -E "Signal signature|Reaction time|At R = 1 us" runs_$DEV/*.txt
  for i in 1 2 3 4 5; do
    paste runs_$DEV/rival_v0_run$i.dat runs_$DEV/rival_fast_run$i.dat | awk -v r=$i 'NR==9 || NR==12 {printf "run %d  R=%.4f  V0=%.2f  fast=%.2f  lost=%.2f\n", r, $1, $2, $5, $5-$2}'
  done
  echo "Pick the median run by the lost= value at R=1.0000, then run:  bash run_rival.sh $DEV <N>"
else
  cp runs_$DEV/rival_v0_run$N.dat rival_v0.dat
  cp runs_$DEV/rival_fast_run$N.dat rival_fast.dat
  paste rival_v0.dat rival_fast.dat | awk 'BEGIN{split("0 2 5 7 9 10 11 20 30",a," "); for(i in a) keep[a[i]+2]=1} NR>1 && (NR in keep) {printf "%.4f & %.2f & %.2f & %.2f \\\\ \\hline\n", $1, $2, $5, $5-$2}' > sweep_${DEV}_rows.tex
  paste rival_v0.dat rival_fast.dat | awk 'NR>1 {printf "%.4f  V0_pnl=%.2f V0_won=%d  fast_pnl=%.2f fast_won=%d  lost=%.2f\n", $1, $2, $3, $5, $6, $5-$2}' > sweep_${DEV}_all.txt
  cat sweep_${DEV}_all.txt
  gnuplot plot_money_lost.gp
  mv money_lost.png money_lost_$DEV.png
  gcc --version | head -1
fi