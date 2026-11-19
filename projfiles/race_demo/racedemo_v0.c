#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/resource.h>
#include "timing.h"
#include "../trade_io.h"
#include "rivalbot.h"

// Assigned Group 20 SMA windows for stress_full.csv
#define SHORT_WINDOW 35
#define LONG_WINDOW  200
#define MAX_BARS     90000
#define FILE_NAME    "../csv_files/stress_full.csv"

#define DRAW_EVERY_NS 100000000ULL   /* redraw every 100 ms of wall time */
#define RIVAL_R_NS    1000.0         /* standard rival reaction time: 1 us */
#define MAX_SIGNALS   200000

typedef struct {
    long long second;
    double open, high, low, close;
    int trades;
} OHLCBar;

static OHLCBar bars[MAX_BARS];
static int num_bars = 0;

static double short_prices[SHORT_WINDOW] = {0};
static double long_prices[LONG_WINDOW]   = {0};
static double short_sma = 0.0, long_sma = 0.0;

static double prev_d = 0.0;
static int has_prev_d = 0;
static int buy_count = 0, sell_count = 0;

static long long ohlc_second = -1;
static double ohlc_open = 0.0, ohlc_high = 0.0, ohlc_low = 0.0, ohlc_close = 0.0;
static int ohlc_trades = 0;

static double pq_sum = 0, q_sum = 0;

static double vwap(double new_p, double new_q)
{
    pq_sum += new_p * new_q;
    q_sum  += new_q;
    return pq_sum / q_sum;
}

static void save_ohlc_bar(void)
{
    if (num_bars >= MAX_BARS) return;
    bars[num_bars].second = ohlc_second;
    bars[num_bars].open   = ohlc_open;
    bars[num_bars].high   = ohlc_high;
    bars[num_bars].low    = ohlc_low;
    bars[num_bars].close  = ohlc_close;
    bars[num_bars].trades = ohlc_trades;
    num_bars++;
}

static void update_ohlc(double price, long long time_us)
{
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

/* Naive O(N) SMA: re-sums the whole window on every trade */
static double update_sma_static(double price, int trade_count, double buf[], int window)
{
    buf[trade_count % window] = price;
    double sum = 0.0;
    for (int i = 0; i < window; i++) sum += buf[i];
    return sum;
}

static void wait_until(uint64_t target_ns)
{
    while (now_ns() < target_ns) { /* spin */ }
}

static void wait_epoch(time_t t)
{
    struct timespec ts;
    do { clock_gettime(CLOCK_REALTIME, &ts); } while (ts.tv_sec < t);
}

static void draw_status(const char *label, long long sim_us, size_t done,
                        int64_t lag_ns, int64_t lag_max_ns, int buys, int sells,
                        double pnl, int last_sig, double last_px)
{
    printf("\033[H");
    printf("\033[1m=== %s ===\033[0m\033[K\n", label);
    printf("Replay clock : %9.1f s\033[K\n", sim_us / 1e6);
    printf("Trades       : %zu\033[K\n", done);
    printf("LAG now      : %s%12.3f ms\033[0m\033[K\n",
           lag_ns > 1000000 ? "\033[31m" : "\033[32m", lag_ns / 1e6);
    printf("LAG max      : %12.3f ms\033[K\n", lag_max_ns / 1e6);
    printf("BUY / SELL   : %d / %d\033[K\n", buys, sells);
    printf("P&L vs rival : %s%+12.2f USDT\033[0m  (R = 1 us)\033[K\n",
           pnl >= 0 ? "\033[32m" : "\033[31m", pnl);
    if (last_sig != 0)
        printf("Last signal  : %s%s\033[0m at %.2f\033[K\n",
               last_sig > 0 ? "\033[32m" : "\033[31m",
               last_sig > 0 ? "BUY " : "SELL", last_px);
    else
        printf("Last signal  : none yet\033[K\n");
    fflush(stdout);
}

int main(int argc, char *argv[])
{
    double speed = (argc > 1) ? atof(argv[1]) : 1000.0;
    time_t start_at = (argc > 2) ? (time_t)atoll(argv[2]) : 0;
    const char *label = "V0_RACE";

    if (speed <= 0.0) { fprintf(stderr, "speed must be > 0\n"); return 1; }
    if (!open_trades(FILE_NAME)) {
        fprintf(stderr, "Failed to open market data file.\n");
        return 1;
    }

    rival_init(MAX_SIGNALS);
    if (start_at) wait_epoch(start_at);

    long long ts0 = -1;
    uint64_t start = 0, next_draw_ns = 0;
    double lat_sum_ns = 0.0, proc_sum_ns = 0.0;
    int64_t lat_max_ns = 0, proc_max_ns = 0, lag_max_ns = 0;
    size_t trade_count = 0;
    int last_sig = 0;
    double last_px = 0.0, vwap_checksum = 0.0;

    while (next_trade()) {                      /* V0 parses every trade itself */
        double p = trade_price();
        double q = trade_qty();
        long long t = trade_time();

        if (ts0 < 0) {                          /* first trade defines the replay clock origin */
            ts0 = t;
            printf("\033[2J");
            start = now_ns();
            next_draw_ns = start;
        }

        long long delta_us = t - ts0;
        if (delta_us < 0) delta_us = 0;
        uint64_t release_ns = start + (uint64_t)((double)delta_us * 1000.0 / speed);

        wait_until(release_ns);                 /* returns at once if behind */
        uint64_t woke_ns = now_ns();

        /* ---------------- timed work (naive V0) ---------------- */
        int signal = 0;
        vwap_checksum += vwap(p, q);
        update_ohlc(p, t);

        double short_sum = update_sma_static(p, (int)trade_count, short_prices, SHORT_WINDOW);
        double long_sum  = update_sma_static(p, (int)trade_count, long_prices,  LONG_WINDOW);
        if (trade_count >= SHORT_WINDOW - 1) short_sma = short_sum / SHORT_WINDOW;
        if (trade_count >= LONG_WINDOW - 1)  long_sma  = long_sum  / LONG_WINDOW;

        if (trade_count + 1 >= LONG_WINDOW) {
            double d = short_sma - long_sma;
            if (fabs(d) < 1e-6) d = 0.0;
            if (has_prev_d) {
                if      (prev_d <= 0.0 && d > 0.0) { signal =  1; buy_count++;  }
                else if (prev_d >= 0.0 && d < 0.0) { signal = -1; sell_count++; }
            }
            prev_d = d;
            has_prev_d = 1;
        }
        /* ------------------------------------------------------- */

        uint64_t done_ns = now_ns();
        int64_t lag = (int64_t)(woke_ns - release_ns);
        if (lag < 0) lag = 0;
        int64_t proc = (int64_t)(done_ns - woke_ns);
        int64_t latency = lag + proc;           /* release -> decision */

        lat_sum_ns  += (double)latency;
        proc_sum_ns += (double)proc;
        if (latency > lat_max_ns) lat_max_ns = latency;
        if (proc > proc_max_ns)   proc_max_ns = proc;
        if (lag > lag_max_ns)     lag_max_ns = lag;

        rival_on_trade(p);
        if (signal != 0) {
            rival_record_signal(signal, (long long)trade_count, p, (uint64_t)proc);
            last_sig = signal;
            last_px = p;
        }
        trade_count++;

        if (done_ns >= next_draw_ns) {
            draw_status(label, delta_us, trade_count, lag, lag_max_ns,
                        buy_count, sell_count, rival_pnl(RIVAL_R_NS, NULL, NULL),
                        last_sig, last_px);
            next_draw_ns = done_ns + DRAW_EVERY_NS;
        }
    }

    uint64_t end = now_ns();
    close_trades();

    if (ohlc_trades > 0) save_ohlc_bar();

        double ohlc_checksum = 0.0;

    for (int i = 0; i < num_bars; i++) {
        ohlc_checksum += bars[i].open;
        ohlc_checksum += bars[i].high;
        ohlc_checksum += bars[i].low;
        ohlc_checksum += bars[i].close;
    }
    double elapsed_ms = (double)(end - start) / 1e6;
    double wall_s = (double)(end - start) / 1e9;
    double proc_s = proc_sum_ns / 1e9;
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
#ifdef __APPLE__
    double peak_mb = ru.ru_maxrss / (1024.0 * 1024.0);
#else
    double peak_mb = ru.ru_maxrss / 1024.0;
#endif



    draw_status(label, (long long)((end - start) / 1000.0 * speed), trade_count, 0,
                lag_max_ns, buy_count, sell_count, rival_pnl(RIVAL_R_NS, NULL, NULL),
                last_sig, last_px);
    printf("\n--- summary: %s ---\n", label);
    printf("\nTrades replayed   : %zu\n", trade_count);
    printf("Trades per second : %.0f\n", elapsed_ms > 0 ? trade_count / (elapsed_ms / 1000.0) : 0.0);
    printf("Wall time         : %.3f s\n", (double)(end - start) / 1e9);
    printf("Total processing  : %.3f ms\n", proc_sum_ns / 1e6);
    printf("Avg processing    : %.1f ns\n", trade_count ? proc_sum_ns / trade_count : 0.0);
    printf("Worst processing  : %lld ns\n", (long long)proc_max_ns);
    printf("Avg latency       : %.1f ns\n", trade_count ? lat_sum_ns / trade_count : 0.0);
    printf("Worst latency     : %lld ns\n", (long long)lat_max_ns);
    printf("Max lag           : %.3f ms\n", (double)lag_max_ns / 1e6);   /* existing line */
    printf("Engine capacity   : %.0f trades/s\n", proc_s > 0 ? trade_count / proc_s : 0.0);

    printf("Peak memory (RSS) : %.1f MB\n", peak_mb);

    printf("\n=== Execution Results ===\n");                            /* existing line */    printf("Processed Trades : %zu\n", trade_count);
    printf("BUY Signals      : %d\n", buy_count);
    printf("SELL Signals     : %d\n", sell_count);
    printf("Final VWAP       : %.8f\n", q_sum > 0.0 ? pq_sum / q_sum : 0.0);
    printf("VWAP Checksum    : %.8f\n", vwap_checksum);
    printf("Total OHLC Bars  : %d\n", num_bars);
    printf("OHLC Checksum    : %.8f\n", ohlc_checksum);


    rival_report(label);
    rival_free();
    return 0;
}
