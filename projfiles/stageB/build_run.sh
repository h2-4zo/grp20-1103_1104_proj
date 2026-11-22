#!/bin/sh
# Usage: ./build_run.sh [csv_file] [max_trades]
# Example on the Pi:  ./build_run.sh ../csv_files/stress_full.csv
# Pin to one core for steadier numbers on the Pi:  taskset -c 2 ./bench_vwap ...
set -e
CC=${CC:-gcc}
$CC -O3 -c sums_c.c -o sums_c.o
$CC -O3 -ffast-math -DFAST -c sums_c.c -o sums_c_fast.o
$CC -O3 -c vwap_asm.S -o vwap_asm.o
$CC -O3 bench_vwap.c sums_c.o sums_c_fast.o vwap_asm.o -o bench_vwap -lm
./bench_vwap "$@"
