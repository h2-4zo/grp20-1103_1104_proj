CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LDLIBS  = -lm

# Files compiled into stress_full
SRCS    = stress_full_trades.c open_trades_ohlc.c open_trades_vwap_sma.c \
          open_trades_signal.c
HEADERS = open_trades.h timing.h

all: stress_full

stress_full: $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(SRCS) -o $@ $(LDLIBS)

# Build and run in one go (also makes sure ./files exists)
run: stress_full
	mkdir -p files
	./stress_full

clean:
	rm -f stress_full

.PHONY: all run clean