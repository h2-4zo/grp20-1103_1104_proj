#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../timing.h"
#include "../led.h"
#include <string.h>

// Assigned Group 20 SMA windows for stress_full.csv
#define SHORT_WINDOW 35
#define LONG_WINDOW 200

#define MAX_BARS 90000          /* Maximum 1-second bars in a day */
#define FILE_NAME "../stageB/stress_full.csv"

typedef struct {
    long long second;
    double open, high, low, close;
    int trades;
} OHLCBar;

OHLCBar bars[MAX_BARS];
int num_bars = 0;

// Arrays for storing window prices
double short_prices[SHORT_WINDOW] = {0};
double long_prices[LONG_WINDOW] = {0};

double short_sum = 0.0, long_sum = 0.0;
double short_sma = 0.0, long_sma = 0.0;

int trade_count = 0;
double prev_d = 0.0;
int has_prev_d = 0;
int buy_count = 0;
int sell_count = 0;

// OHLC state
long long ohlc_second = -1;
double ohlc_open = 0.0, ohlc_high = 0.0, ohlc_low = 0.0, ohlc_close = 0.0;
int ohlc_trades = 0;

// VWAP tracking
double pq_sum = 0, q_sum = 0;

double vwap(double new_p, double new_q) {
    pq_sum += new_p * new_q;
    q_sum += new_q;
    return pq_sum / q_sum;
}

void save_ohlc_bar(void) {
    if (num_bars >= MAX_BARS) return;
    bars[num_bars].second = ohlc_second;
    bars[num_bars].open   = ohlc_open;
    bars[num_bars].high   = ohlc_high;
    bars[num_bars].low    = ohlc_low;
    bars[num_bars].close  = ohlc_close;
    bars[num_bars].trades = ohlc_trades;
    num_bars++;
}

void update_ohlc(double price, long long time_us) {
    long long sec = time_us / 1000000;
    if (ohlc_trades > 0 && sec == ohlc_second) {
        if (price > ohlc_high) ohlc_high = price;
        if (price < ohlc_low)  ohlc_low  = price;
        ohlc_close = price;
        ohlc_trades++;
    } else {
        if (ohlc_trades > 0) save_ohlc_bar();   
        ohlc_second = sec;
        ohlc_open = ohlc_high = ohlc_low = ohlc_close = price;
        ohlc_trades = 1;
    }
}

// Naive O(N) SMA recalculation loop
double update_sma_static(double price, int trade_count,
                         double buf[], int window)
{
    int index = trade_count % window;
    buf[index] = price;

    double sum = 0.0;

    for (int i = 0; i < window; i++) {
        sum += buf[i];
    }

    return sum;
}


/* Convert a decimal string into a double */
static double my_atof(const char *p)
{
    long long mant = 0;
    int decimals = 0, seen_dot = 0;

    while (*p) {
        if (*p == '.') {
            seen_dot = 1;
        } else {
            mant = mant * 10 + (*p - '0');
            if (seen_dot) decimals++;
        }
        p++;
    }

    static const double pow10_tab[] = {
        1, 1e1, 1e2, 1e3, 1e4,
        1e5, 1e6, 1e7, 1e8, 1e9
    };

    return (double)mant / pow10_tab[decimals];
}

/* Convert a timestamp string into a long long */
static long long my_atoll(const char *p)
{
    long long v = 0;

    while (*p >= '0' && *p <= '9') {
        v = v * 10 + (*p - '0');
        p++;
    }

    return v;
}

/* Read one trade from the CSV file */
int read_trade(FILE *fp, long long *ts,
               double *price, double *qty, int *is_buy)
{
    char line[256];

    while (fgets(line, sizeof line, fp) != NULL) {

        char *tok = strtok(line, ",\n");
        int field = 1;

        while (tok != NULL) {

            if (field == 2) {
                *price = my_atof(tok);
            }
            else if (field == 3) {
                *qty = my_atof(tok);
            }
            else if (field == 5) {
                *ts = my_atoll(tok);
            }
            else if (field == 6) {
                *is_buy = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;
            }

            field++;
            tok = strtok(NULL, ",\n");
        }

        return 1;
    }

    return 0;
}


int main(void) {
    FILE *fp = fopen(FILE_NAME, "r");

if (fp == NULL) {
    perror(FILE_NAME);
    return 1;
}

    double vwap_checksum = 0.0;  // Track calculated VWAP values

uint64_t start_time = now_ns();

long long t;
double p, q;
int is_buy;

while (read_trade(fp, &t, &p, &q, &is_buy)) {

        double current_vwap = vwap(p, q);
vwap_checksum += current_vwap;
update_ohlc(p, t);

        // Naive window summation
        short_sum = update_sma_static(p, trade_count, short_prices, SHORT_WINDOW);
        long_sum  = update_sma_static(p, trade_count, long_prices, LONG_WINDOW);

        // Corrected 0-indexed window condition fixes off-by-one bug
        if (trade_count >= SHORT_WINDOW - 1) {
            short_sma = short_sum / SHORT_WINDOW;
        }

        if (trade_count >= LONG_WINDOW - 1) {
            long_sma = long_sum / LONG_WINDOW;
        }

        int signal = 0;

// Check crossover only when long SMA is available
if (trade_count >= LONG_WINDOW - 1) {

    double current_d = short_sma - long_sma;

    if (has_prev_d) {
        if (prev_d <= 0.0 && current_d > 0.0) {
            signal = 1;     // BUY
        }
        else if (prev_d >= 0.0 && current_d < 0.0) {
            signal = -1;    // SELL
        }
    }

    prev_d = current_d;
    has_prev_d = 1;
}

// Count signals
if (signal == 1) {
    buy_count++;
}
else if (signal == -1) {
    sell_count++;
}

    trade_count++;

} // END of while (next_trade()) loop

// Save final OHLC bar
if (ohlc_trades > 0) {
    save_ohlc_bar();
}

uint64_t end_time = now_ns();
fclose(fp);

double ohlc_checksum = 0.0;

for (int i = 0; i < num_bars; i++) {
    ohlc_checksum += bars[i].open;
    ohlc_checksum += bars[i].high;
    ohlc_checksum += bars[i].low;
    ohlc_checksum += bars[i].close;
}

    double elapsed_ms = (double)(end_time - start_time) / 1e6;
    double latency_per_trade_ns = 0.0;

    if (trade_count > 0) {
    latency_per_trade_ns =
        (double)(end_time - start_time) / trade_count;
}

    printf("=== Version 0 (Baseline) Execution Results ===\n");
    printf("Processed Trades : %d\n", trade_count);
    printf("BUY Signals      : %d\n", buy_count);
    printf("SELL Signals     : %d\n", sell_count);
    printf("Final VWAP       : %.8f\n",
       q_sum > 0.0 ? pq_sum / q_sum : 0.0);

    printf("VWAP Checksum    : %.8f\n", vwap_checksum);
    printf("Total OHLC Bars  : %d\n", num_bars);
    printf("OHLC Checksum    : %.8f\n", ohlc_checksum);
    printf("Total Time       : %.4f ms\n", elapsed_ms);
    printf("Avg Time/Trade  : %.2f ns\n", latency_per_trade_ns);

    return 0;
}