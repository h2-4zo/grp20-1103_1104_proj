# Makefile - Stage B versions
#
# Run make from the folder that contains the source files.
# The binaries are written into this same folder.
#
#   make            build every version
#   make stageB_V0  baseline: stageb_p4_v1.c at -O0
#   make stageB_V1  stageb_p4_v1.c at -O2 and -O3
#   make stageB_V2  stageb_p4_v2_upd.c + the open_trades_*.c files at -O0, -O2, -O3
#   make stageB_V3  stageb_p4_v3.c + the open_trades_*.c files at -O0, -O2, -O3
#   make stageB_V4  stageb_p4_v4.c + the open_trades_*_fp.c files at -O0, -O2, -O3
#   make clean      delete the stageB binaries
#
# On the Pi, add the CPU flag:   make EXTRA=-mcpu=cortex-a76
# Run the binaries from this folder (./stageB_V0), because the CSV paths
# in the code (../csv_files/...) are relative to where you run them.

CC           = gcc
CFLAGS_BASE  = -Wall -Wextra -I..
EXTRA       ?=
LDLIBS       = -lm

# Source files (edit here if your file names differ)
V1_SRC     = stageb_p4_v1.c
V2_SRC     = stageb_p4_v2_upd.c
V3_SRC     = stageb_p4_v3.c
V4_SRC     = stageb_p4_v4.c
LIB_SRC    = open_trades_ohlc.c open_trades_signal.c open_trades_vwap_sma.c open_trades_gnuplot.c
LIB_FP_SRC = open_trades_ohlc_fp.c open_trades_signal_fp.c open_trades_vwap_sma_fp.c open_trades_gnuplot.c
HDRS       = open_trades.h
HDRS_FP    = open_trades_fp.h

# Course helper files in the parent folder (only used so make rebuilds when they change)
PARENT_DEPS = $(wildcard ../timing.h ../led.h ../trade_io.c ../trade_io.h)

# Output binaries (in this folder)
V0_BIN  = stageB_V0
V1_BINS = stageB_V1_O2 stageB_V1_O3
V2_BINS = stageB_V2_O2 
V3_BINS = stageB_V3_O2 
V4_BINS = stageB_V4_O2 

.PHONY: all stageB_V1 stageB_V2 stageB_V3 stageB_V4 clean

all: stageB_V0 stageB_V1 stageB_V2 stageB_V3 stageB_V4

# stageB_V1, stageB_V2, stageB_V3, and stageB_V4 each build a group of binaries
stageB_V1: $(V1_BINS)
stageB_V2: $(V2_BINS)
stageB_V3: $(V3_BINS)
stageB_V4: $(V4_BINS)

# V0: v1.c only, no optimisation (the baseline). stageB_V0 is the binary itself.
$(V0_BIN): $(V1_SRC) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O0 $(EXTRA) $< -o $@ $(LDLIBS)

# V1: v1.c with -O2 and -O3  (% is the optimisation digit)
stageB_V1_O%: $(V1_SRC) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O$* $(EXTRA) $< -o $@ $(LDLIBS)

# V2: v2_upd.c + the other open_trades C files + header, at -O0, -O2, -O3
stageB_V2_O%: $(V2_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 $(EXTRA) $(V2_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

# V3: v3.c + the other open_trades C files + header, at -O0, -O2, -O3
stageB_V3_O%: $(V3_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 $(EXTRA) $(V3_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

# V4: v4.c + the open_trades *_fp C files + open_trades_fp.h, at -O0, -O2, -O3
stageB_V4_O%: $(V4_SRC) $(LIB_FP_SRC) $(HDRS_FP) $(PARENT_DEPS)
	$(CC) $(CFLAGS_BASE) -O2 $(EXTRA) $(V4_SRC) $(LIB_FP_SRC) -o $@ $(LDLIBS)

clean:
	rm -f $(V0_BIN) $(V1_BINS) $(V2_BINS) $(V3_BINS) $(V4_BINS)


# # Makefile - Stage B versions
# #
# # Run make from the folder that contains the source files.
# # The binaries are written into this same folder.
# #
# #   make            build every version
# #   make stageB_V0  baseline: stageb_p4_v1.c at -O0
# #   make stageB_V1  stageb_p4_v1.c at -O2 and -O3
# #   make stageB_V2  stageb_p4_v2_upd.c + the open_trades_*.c files at -O0, -O2, -O3
# #   make stageB_V3  stageb_p4_v3.c + the open_trades_*.c files at -O0, -O2, -O3
# #   make clean      delete the stageB binaries
# #
# # On the Pi, add the CPU flag:   make EXTRA=-mcpu=cortex-a76
# # Run the binaries from this folder (./stageB_V0), because the CSV paths
# # in the code (../csv_files/...) are relative to where you run them.

# CC           = gcc
# CFLAGS_BASE  = -Wall -Wextra -I..
# EXTRA       ?=
# LDLIBS       = -lm

# # Source files (edit here if your file names differ)
# V1_SRC  = stageb_p4_v1.c
# V2_SRC  = stageb_p4_v2_upd.c
# V3_SRC  = stageb_p4_v3.c
# LIB_SRC = open_trades_ohlc.c open_trades_signal.c open_trades_vwap_sma.c open_trades_gnuplot.c
# HDRS    = open_trades.h

# # Course helper files in the parent folder (only used so make rebuilds when they change)
# PARENT_DEPS = $(wildcard ../timing.h ../led.h ../trade_io.c ../trade_io.h)

# # Output binaries (in this folder)
# V0_BIN  = stageB_V0
# V1_BINS = stageB_V1_O2 stageB_V1_O3
# V2_BINS = stageB_V2_O0 stageB_V2_O2 stageB_V2_O3
# V3_BINS = stageB_V3_O0 stageB_V3_O2 stageB_V3_O3

# .PHONY: all stageB_V1 stageB_V2 stageB_V3 clean

# all: stageB_V0 stageB_V1 stageB_V2 stageB_V3

# # stageB_V1, stageB_V2 and stageB_V3 each build a group of binaries
# stageB_V1: $(V1_BINS)
# stageB_V2: $(V2_BINS)
# stageB_V3: $(V3_BINS)

# # V0: v1.c only, no optimisation (the baseline). stageB_V0 is the binary itself.
# $(V0_BIN): $(V1_SRC) $(PARENT_DEPS)
# 	$(CC) $(CFLAGS_BASE) -O0 $(EXTRA) $< -o $@ $(LDLIBS)

# # V1: v1.c with -O2 and -O3  (% is the optimisation digit)
# stageB_V1_O%: $(V1_SRC) $(PARENT_DEPS)
# 	$(CC) $(CFLAGS_BASE) -O$* $(EXTRA) $< -o $@ $(LDLIBS)

# # V2: v2_upd.c + the other open_trades C files + header, at -O0, -O2, -O3
# stageB_V2_O%: $(V2_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
# 	$(CC) $(CFLAGS_BASE) -O$* $(EXTRA) $(V2_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

# # V3: v3.c + the other open_trades C files + header, at -O0, -O2, -O3
# stageB_V3_O%: $(V3_SRC) $(LIB_SRC) $(HDRS) $(PARENT_DEPS)
# 	$(CC) $(CFLAGS_BASE) -O$* $(EXTRA) $(V3_SRC) $(LIB_SRC) -o $@ $(LDLIBS)

# clean:
# 	rm -f $(V0_BIN) $(V1_BINS) $(V2_BINS) $(V3_BINS)