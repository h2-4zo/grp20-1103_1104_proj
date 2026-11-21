# Makefile - Stage B
#
# Two groups of programs:
#
#   compare_fixed    double_naive, double_running, fixed_naive, fixed_running
#                    (each one compiled with open_trades.c and open_trades.h)
#   efficiency_run   the efficiency ladder
#                      V0  stageb_p4_v1.c + trade_io.c at -O0 (no optimisation)
#                      V1  stageb_p4_v1.c + trade_io.c at -O2 and -O3
#                          (stageb_p4_v1.c must #include "trade_io.h", not trade_io.c)
#                      V2  + open_trades.c / open_trades.h
#                      V3  + open_trades.c / open_trades.h
#                      V4  + open_trades_fp.c / open_trades_fp.h
#                      V5  + open_trades_fp.c / open_trades_fp.h
#
#   make compare_fixed          build the 4 compare programs
#   make efficiency_run         build V0 to V5
#   make run compare_fixed      build, then run the 4 compare programs
#   make run efficiency_run     build, then run V0 to V5
#   make run                    build and run everything
#   make clean                  delete the binaries
#
# The binaries are written into this folder. Run them from this folder,
# because the CSV paths in the code (../csv_files/...) are relative to it.
# On the Pi, add the CPU flag:   make EXTRA=-mcpu=cortex-a76

CC           = gcc
CFLAGS_BASE  = -Wall -Wextra -I..
EXTRA       ?= 
LDLIBS       = -lm

# Source files (edit here if your file names differ)
V1_SRC              = stageb_p4_v1.c
V2_SRC              = stageb_p4_v2.c
V3_SRC              = stageb_p4_v3.c
V4_SRC              = stageb_p4_v4.c
V5_SRC              = stageb_p4_v5.c
V6_SRC				= stageb_p4_v6.c
DOUBLE_NAIVE_SRC    = stageb_double_naive.c
DOUBLE_RUNNING_SRC  = stageb_double_running.c
FIXED_NAIVE_SRC     = stageb_fixed_naive.c
FIXED_RUNNING_SRC   = stageb_fixed_running.c

LIB_SRC    		= open_trades.c
HDRS       		= open_trades.h
LIB_FP_SRC 		= open_trades_fp.c
HDRS_FP    		= open_trades_fp.h
LIB_STAGEC_SRC	= stagec_open_trade.c
HDRS_STAGEC		= stagec_open_trade.h

# Course helper files in the parent folder (only so make rebuilds when they change)
PARENT_DEPS = $(wildcard ../timing.h ../led.h)

# trade_io.c / trade_io.h are used by V0 and V1. make looks in this folder, then the parent.
TRADE_IO_SRC = $(firstword $(wildcard trade_io.c ../trade_io.c))
TRADE_IO_HDR = $(firstword $(wildcard trade_io.h ../trade_io.h))
CHECK_TRADE_IO = @test -n "$(TRADE_IO_SRC)" || { echo "trade_io.c not found (looked in . and ..)"; exit 1; }

# Output binaries (all compiled at -O2 except V0 and V1)
COMPARE_BINS    = stageB_double_naive stageB_double_running \
                  stageB_fixed_naive stageB_fixed_running
EFFICIENCY_BINS = stageB_V0 stageB_V1_O2 stageB_V1_O3 \
                  stageB_V2_O2 stageB_V3_O2 stageB_V4_O2 stageB_V5_O2 stageB_V6_O2
ALL_BINS        = $(COMPARE_BINS) $(EFFICIENCY_BINS)

.PHONY: all compare_fixed efficiency_run run clean

all: compare_fixed efficiency_run

compare_fixed:  $(COMPARE_BINS)
efficiency_run: $(EFFICIENCY_BINS)

# ---------------- compare_fixed (open_trades.c + open_trades.h) ----------------

stageB_double_naive: $(DOUBLE_NAIVE_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) $(EXTRA) $(DOUBLE_NAIVE_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

stageB_double_running: $(DOUBLE_RUNNING_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) $(EXTRA) $(DOUBLE_RUNNING_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

stageB_fixed_naive: $(FIXED_NAIVE_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) $(EXTRA) $(FIXED_NAIVE_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

stageB_fixed_running: $(FIXED_RUNNING_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) $(EXTRA) $(FIXED_RUNNING_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

# ---------------- efficiency_run ----------------

# V0: v1.c + trade_io.c, no optimisation (the baseline)
stageB_V0: $(V1_SRC) $(TRADE_IO_SRC) $(TRADE_IO_HDR) $(PARENT_DEPS)
	$(CHECK_TRADE_IO)
	$(CC) $(CFLAGS_BASE) -O0 $(EXTRA) $(V1_SRC) $(TRADE_IO_SRC) -o $@ $(LDLIBS)

# V1: v1.c + trade_io.c with -O2 and -O3  (% is the optimisation digit)
stageB_V1_O%: $(V1_SRC) $(TRADE_IO_SRC) $(TRADE_IO_HDR) $(PARENT_DEPS)
	$(CHECK_TRADE_IO)
	$(CC) $(CFLAGS_BASE) -O$* $(EXTRA) $(V1_SRC) $(TRADE_IO_SRC) -o $@ $(LDLIBS)

stageB_V1_O2_mcpu: $(V1_SRC) $(TRADE_IO_SRC) $(TRADE_IO_HDR) $(PARENT_DEPS)
	$(CHECK_TRADE_IO)
	$(CC) $(CFLAGS_BASE) -O2 -mcpu=cortex-a76 $(EXTRA) $(V1_SRC) $(TRADE_IO_SRC) -o $@ $(LDLIBS)

# V2 and V3: source + open_trades.c + open_trades.h
stageB_V2_O2: $(V2_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 -mcpu=cortex-a76 $(EXTRA) $(V2_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

stageB_V3_O2: $(V3_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 -mcpu=cortex-a76 $(EXTRA) $(V3_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

# V4 and V5: source + open_trades_fp.c + open_trades_fp.h
stageB_V4_O2: $(V4_SRC) $(LIB_FP_SRC) $(HDRS_FP) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 -mcpu=cortex-a76 $(EXTRA) $(V4_SRC) $(LIB_FP_SRC) -o $@ $(LDLIBS)

stageB_V5_O2: $(V5_SRC) $(LIB_FP_SRC) $(HDRS_FP) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 -mcpu=cortex-a76 $(EXTRA) $(V5_SRC) $(LIB_FP_SRC) -o $@ $(LDLIBS)

stageB_V6_O2: $(V6_SRC) $(LIB_STAGEC_SRC) $(HDRS_STAGEC) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 -mcpu=cortex-a76 $(EXTRA) $(V6_SRC) $(LIB_STAGEC_SRC) -o $@ $(LDLIBS)

# ---------------- run ----------------
# "make run compare_fixed" builds that group, then runs its programs.
# "make run" with no group builds and runs everything.

RUN_GOALS := $(filter-out run,$(MAKECMDGOALS))

run: $(if $(RUN_GOALS),$(RUN_GOALS),all)
	@bins=""; \
	if [ -z "$(RUN_GOALS)" ]; then bins="$(ALL_BINS)"; fi; \
	for g in $(RUN_GOALS); do \
	  case $$g in \
	    compare_fixed)  bins="$$bins $(COMPARE_BINS)" ;; \
	    efficiency_run) bins="$$bins $(EFFICIENCY_BINS)" ;; \
	  esac; \
	done; \
	for bin in $$bins; do \
	  echo "=============================="; \
	  echo "Running ./$$bin ..."; \
	  echo "=============================="; \
	  ./$$bin || exit 1; \
	  echo ""; \
	done

clean:
	rm -f $(ALL_BINS)