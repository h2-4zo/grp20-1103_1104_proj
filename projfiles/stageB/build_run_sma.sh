#!/bin/sh
# Usage: ./build_run_sma.sh [csv_file | -] [max_trades]
# Example on the Pi:  ./build_run_sma.sh ../csv_files/stress_full.csv
# For steadier numbers on the Pi:  taskset -c 2 ./bench_sma_signal ../csv_files/stress_full.csv
set -e
CC=${CC:-gcc}
$CC -O3 -c sma_signal_c.c -o sma_signal_c.o
$CC -O3 -c sma_signal_asm.S -o sma_signal_asm.o
$CC -O3 bench_sma_signal.c sma_signal_c.o sma_signal_asm.o -o bench_sma_signal -lm
./bench_sma_signal "$@"
