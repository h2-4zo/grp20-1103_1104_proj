CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LDLIBS  = -lm

# Files shared by both versions
SHARED  = open_trades_ohlc.c open_trades_gnuplot.c \
          open_trades_vwap_sma.c open_trades_signal.c
HEADERS = open_trades.h

all: test20 dev_1m stress_full

# test20: plot trades 1..20
test20: test20_open_trades.c $(SHARED) $(HEADERS)
	$(CC) $(CFLAGS) -DPLOT_START=1 -DPLOT_COUNT=20 \
	    test20_open_trades.c $(SHARED) -o $@ $(LDLIBS)

# dev_1M: uses the defaults from open_trades.h
dev_1m: 1m_open_trades.c $(SHARED) $(HEADERS)
	$(CC) $(CFLAGS) 1m_open_trades.c $(SHARED) -o $@ $(LDLIBS)

stress_full: stress_full_open_trades.c $(SHARED) $(HEADERS)
	$(CC) $(CFLAGS) stress_full_open_trades.c $(SHARED) -o $@ $(LDLIBS)

# Build and run in one go (also makes sure ./files exists)
run-test20: test20
	mkdir -p files
	./test20

run-dev_1m: dev_1m
	mkdir -p files
	./dev_1m

run-stress_full: stress_full
	mkdir -p files
	./stress_full

clean:
	rm -f test20 dev_1m stress_full

.PHONY: all clean run-test20 run-1m stress_full