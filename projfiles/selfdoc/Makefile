CC   = gcc
INC  = -I. -I.. -I../stageB -I../stageC
WARN = -Wall
LIBS = -lm

# every header, so editing a .h triggers a rebuild
HDRS := $(wildcard *.h ../*.h ../stageB/*.h ../stageC/*.h)

# source sets (stageB and stageC live in the parent of selfdoc)
V1_SRC = ../stageB/stageb_p4_v1.c ../stageB/trade_io.c
V2_SRC = ../stageB/stageb_p4_v2.c ../stageB/open_trades.c
V3_SRC = ../stageB/stageb_p4_v3.c ../stageB/open_trades.c
V4_SRC = ../stageB/stageb_p4_v4.c ../stageB/open_trades_fp.c
V5_SRC = ../stageB/stageb_p4_v5.c ../stageB/open_trades_fp.c
V6_SRC = ../stageC/stagec_malloc_noreplay.c ../stageC/stagec_open_trade.c

# $(call build,<flags>) compiles the .c files in the prerequisites into $@
define build
	$(CC) $(1) $(INC) $(WARN) -o $@ $(filter %.c,$^) $(LIBS)
endef

BASE = final_V0 final_V1_O2 final_V1_O3 \
       final_V2_O2 final_V3_O2 final_V4_O2 final_V5_O2 final_V6_O2
PI_ONLY = final_V1_O2_mcpu

ALL = $(BASE)
MCPU =
# the Pi 5 reports aarch64 (a Mac reports arm64)
#   Pi : V2..V6 are built with -mcpu=cortex-a76, and final_V1_O2_mcpu is added
#   Mac: V2..V6 are built without -mcpu, and final_V1_O2_mcpu is skipped
ifeq ($(shell uname -m),aarch64)
MCPU = -mcpu=cortex-a76
ALL += $(PI_ONLY)
endif

all: $(ALL)

# build everything, then run every binary one after another
run: $(ALL)
	@for b in $(ALL); do \
		echo "=============================="; \
		echo "Running ./$$b ..."; \
		echo "=============================="; \
		./$$b; \
		echo; \
	done

# ---------------- same on both machines ----------------
final_V0: $(V1_SRC) $(HDRS)
	$(call build,-O0)

final_V1_O2: $(V1_SRC) $(HDRS)
	$(call build,-O2)

final_V1_O3: $(V1_SRC) $(HDRS)
	$(call build,-O3)

# ---------------- V2 to V6: -mcpu on the Pi only ----------------
final_V2_O2: $(V2_SRC) $(HDRS)
	$(call build,-O2 $(MCPU))

final_V3_O2: $(V3_SRC) $(HDRS)
	$(call build,-O2 $(MCPU))

final_V4_O2: $(V4_SRC) $(HDRS)
	$(call build,-O2 $(MCPU))

final_V5_O2: $(V5_SRC) $(HDRS)
	$(call build,-O2 $(MCPU))

final_V6_O2: $(V6_SRC) $(HDRS)
	$(call build,-O2 $(MCPU))

# ---------------- Pi only ----------------
final_V1_O2_mcpu: $(V1_SRC) $(HDRS)
	$(call build,-O2 -mcpu=cortex-a76)

clean:
	rm -f $(BASE) $(PI_ONLY)

.PHONY: all run clean
