#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>
#include "timing.h"

/* LED header: default = mainboard LEDs. Build with -DBB for the breadboard LEDs. */
#ifdef BB
#include "led_breadboard.h"
#else
#include "led_mainboard.h"
#endif

#include "open_trades_fp.h"
#include "rivalbot.h"

#define SHORT_WINDOW 35
#define LONG_WINDOW  200

#define FILE_NAME "../csv_files/stress_full.csv"
// #define FILE_NAME "../csv_files/dev_1M_grp20.csv"
// #define FILE_NAME "../csv_files/test20_grp20.csv"

#define DRAW_EVERY_NS   100000000ULL   /* redraw the status block every 100 ms of wall time */
#define RIVAL_R_NS      1000.0         /* standard rival reaction time: 1 us                 */
#define MAX_SIGNALS     200000

Trade *trades = NULL;

/* ---------------------------- parsers ---------------------------- */

static double my_atof(const char *p)
{
    long long mant = 0;
    int decimals = 0, seen_dot = 0;
    while (*p) {
        if (*p == '.') seen_dot = 1;
        else { mant = mant * 10 + (*p - '0'); if (seen_dot) decimals++; }
        p++;
    }
    static const double pow10_tab[] = {1,1e1,1e2,1e3,1e4,1e5,1e6,1e7,1e8,1e9};
    return (double)mant / pow10_tab[decimals];
}

static long long my_atoll(const char *p)
{
    long long v = 0;
    while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); p++; }
    return v;
}

static long long my_atofixed(const char *p)
{
    long long whole = 0, frac = 0;
    int decimals = 0;
    while (*p >= '0' && *p <= '9') { whole = whole * 10 + (*p - '0'); p++; }
    if (*p == '.') {
        p++;
        while (decimals < 2 && *p >= '0' && *p <= '9') { frac = frac * 10 + (*p - '0'); decimals++; p++; }
    }
    while (decimals++ < 2) frac *= 10;
    return whole * PRICE_SCALE + frac;
}

static char *next_field(char **save)
{
    char *p = *save;
    if (p == NULL) return NULL;
    while (*p == ',' || *p == '\n') p++;
    if (*p == '\0') { *save = NULL; return NULL; }
    char *tok = p;
    while (*p && *p != ',' && *p != '\n') p++;
    if (*p) { *p = '\0'; *save = p + 1; } else *save = NULL;
    return tok;
}

static int read_trades(FILE *fp, Trade *tr)
{
    char line[256];
    if (fgets(line, sizeof line, fp) == NULL) return 0;

    char *save = line, *tok;
    int field = 1;
    while ((tok = next_field(&save)) != NULL) {
        if      (field == 2) tr->price = my_atofixed(tok);        /* price  */
        else if (field == 3) tr->qty   = my_atof(tok);            /* qty    */
        else if (field == 5) tr->ts    = my_atoll(tok);           /* time   */
        else if (field == 6) tr->is_buy = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;
        field++;
    }
    return 1;
}

/* ---------------------------- replay ----------------------------- */

/* busy-wait until now_ns() >= target_ns. If already past, return at once (= we are behind). */
static void wait_until(uint64_t target_ns)
{
    while (now_ns() < target_ns) { /* spin */ }
}

/* spin until the wall clock reaches the given epoch second (start both windows together) */
static void wait_epoch(time_t t)
{
    struct timespec ts;
    do { clock_gettime(CLOCK_REALTIME, &ts); } while (ts.tv_sec < t);
}

/* Redraw the live status block in place (cursor home, overwrite each line). */
static void draw_status(const char *label, long long sim_us, size_t done, size_t n,
                        int64_t lag_ns, int64_t lag_max_ns, int buys, int sells,
                        double pnl, int last_sig, double last_px)
{
    printf("\033[H");
    printf("\033[1m=== %s ===\033[0m\033[K\n", label);
    printf("Replay clock : %9.1f s\033[K\n", sim_us / 1e6);
    printf("Trades       : %zu / %zu\033[K\n", done, n);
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

/*
 * replay_run: paced replay of an in-memory trade array.
 *   slow    : 1 = naive re-summed SMA, 0 = fast running-sum SMA
 *   use_led : 1 = drive the LEDs on each signal
 *   label   : used in the display AND in the rival_<label>.dat file name (no spaces!)
 */
static void replay_run(Trade *trades, size_t n, int short_w, int long_w, double speed,
                       long long max_sim_us, const char *label, int slow, int use_led)
{
    if (trades == NULL || n == 0 || speed <= 0.0) return;

    reset_engine_state();

    double pq_sum = 0.0, q_sum = 0.0;
    long long short_sum = 0, long_sum = 0;
    long long *short_prices = calloc(short_w, sizeof(long long));
    long long *long_prices  = calloc(long_w,  sizeof(long long));
    if (short_prices == NULL || long_prices == NULL) {
        perror("calloc"); free(short_prices); free(long_prices); return;
    }

    rival_init(MAX_SIGNALS);                 /* before the loop: no malloc while racing */
    if (use_led) led_init();

    double  lat_sum_ns = 0.0, proc_sum_ns = 0.0;
    int64_t lat_max_ns = 0, proc_max_ns = 0, lag_max_ns = 0;
    size_t  processed = 0;
    int     last_sig = 0;
    double  last_px = 0.0, vwap_checksum = 0.0;

    long long ts0 = trades[0].ts;
    printf("\033[2J");                        /* clear screen once */
    uint64_t start = now_ns();                /* wall-clock origin of the replay clock */
    uint64_t next_draw_ns = start;

    for (size_t i = 0; i < n; i++) {
        long long delta_us = trades[i].ts - ts0;      /* market time elapsed */
        if (delta_us < 0) delta_us = 0;
        if (max_sim_us > 0 && delta_us > max_sim_us) break;

        /* release time on the replay clock: start + delta / speed */
        uint64_t release_ns = start + (uint64_t)((double)delta_us * 1000.0 / speed);

        wait_until(release_ns);               /* returns immediately if we are behind */
        uint64_t woke_ns = now_ns();

        /* ---------------- timed work ---------------- */
        trades[i].signal = 0;
        double price = (double)trades[i].price / PRICE_SCALE;

        vwap_checksum += vwap(price, trades[i].qty, &pq_sum, &q_sum);
        update_ohlc(price, trades[i].ts);
        if (slow) {
            update_sma_static(trades[i].price, (int)i, short_prices, &short_sum, short_w);
            update_sma_static(trades[i].price, (int)i, long_prices,  &long_sum,  long_w);
        } else {
            update_sma_running(trades[i].price, (int)i, short_prices, &short_sum, short_w);
            update_sma_running(trades[i].price, (int)i, long_prices,  &long_sum,  long_w);
        }
        if (i + 1 >= (size_t)long_w)
            signal_check(short_sum, long_sum, short_w, long_w, &trades[i].signal);
        /* -------------------------------------------- */

        uint64_t done_ns = now_ns();
        int64_t lag  = (int64_t)(woke_ns - release_ns);   /* backlog: how far behind the clock */
        if (lag < 0) lag = 0;
        int64_t proc = (int64_t)(done_ns - woke_ns);      /* pure processing time */
        int64_t latency = lag + proc;                     /* release -> decision */

        lat_sum_ns  += (double)latency;
        proc_sum_ns += (double)proc;
        if (latency > lat_max_ns) lat_max_ns = latency;
        if (proc > proc_max_ns)   proc_max_ns = proc;
        if (lag > lag_max_ns)     lag_max_ns = lag;
        processed++;

        /* rival bot: fill previous signal's "next price" first, then record this signal */
        rival_on_trade(price);
        if (trades[i].signal != 0) {
            rival_record_signal(trades[i].signal, (long long)i, price, (uint64_t)proc);
            last_sig = trades[i].signal;
            last_px = price;
            if (use_led) {                    /* after done_ns, so LED cost is not in proc */
                if (last_sig > 0) { led_off(LED_RED);   led_on(LED_GREEN); }
                else              { led_off(LED_GREEN); led_on(LED_RED);   }
            }
        }

        /* live display, rate-limited so printing doesn't distort the race */
        if (done_ns >= next_draw_ns) {
            draw_status(label, delta_us, processed, n, lag, lag_max_ns,
                        buy_count, sell_count, rival_pnl(RIVAL_R_NS, NULL, NULL),
                        last_sig, last_px);
            next_draw_ns = done_ns + DRAW_EVERY_NS;
        }
    }

    uint64_t end = now_ns();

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
    double peak_mb = ru.ru_maxrss / (1024.0 * 1024.0);   /* macOS: bytes */
#else
    double peak_mb = ru.ru_maxrss / 1024.0;              /* Linux: KB */
#endif

    
    /* final frame, then summary below it */
    draw_status(label, (long long)((end - start) / 1000.0 * speed), processed, n, 0,
                lag_max_ns, buy_count, sell_count, rival_pnl(RIVAL_R_NS, NULL, NULL),
                last_sig, last_px);
    printf("\n--- summary: %s ---\n", label);
    printf("\nTrades replayed   : %zu\n", processed);
    printf("Trades per second : %.0f\n", elapsed_ms > 0 ? processed / (elapsed_ms / 1000.0) : 0.0);
    printf("Wall time         : %.3f s\n", (double)(end - start) / 1e9);
    printf("Total processing  : %.3f ms\n", proc_sum_ns / 1e6);
    printf("Avg processing    : %.1f ns\n", processed ? proc_sum_ns / processed : 0.0);
    printf("Worst processing  : %lld ns\n", (long long)proc_max_ns);
    printf("Avg latency       : %.1f ns\n", processed ? lat_sum_ns / processed : 0.0);
    printf("Worst latency     : %lld ns\n", (long long)lat_max_ns);
    printf("Max lag           : %.3f ms\n", (double)lag_max_ns / 1e6);   /* existing line */
    printf("Engine capacity   : %.0f trades/s\n", proc_s > 0 ? processed / proc_s : 0.0);

    printf("Peak memory (RSS) : %.1f MB\n", peak_mb);
    printf("Trade array       : %.1f MB (%zu bytes x %zu)\n",
           n * sizeof(Trade) / (1024.0 * 1024.0), sizeof(Trade), n);
    printf("\n=== Execution Results ===\n");                            /* existing line */    
    printf("BUY Signals      : %d\n", buy_count);
    printf("SELL Signals     : %d\n", sell_count);
    printf("Final VWAP       : %.8f\n", q_sum > 0.0 ? pq_sum / q_sum : 0.0);
    printf("VWAP Checksum    : %.8f\n", vwap_checksum);
    printf("Total OHLC Bars  : %d\n", num_bars);
    printf("OHLC Checksum    : %.8f\n", ohlc_checksum);


    rival_report(label);                      /* P&L at R=1us + writes rival_<label>.dat sweep */

    if (use_led) { led_off(LED_GREEN); led_off(LED_RED); led_cleanup(); }
    rival_free();
    free(short_prices);
    free(long_prices);
}

/* ------------------------------ main ------------------------------ */

int main(int argc, char *argv[])
{
    double speed    = (argc > 1) ? atof(argv[1]) : 1000.0;
    time_t start_at = (argc > 2) ? (time_t)atoll(argv[2]) : 0;
    int use_led     = (argc > 3) ? atoi(argv[3]) : 0;

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) { perror(FILE_NAME); return 1; }

    /* count lines so we know how many trades to allocate */
    size_t n_lines = 0;
    char buf[256];
    while (fgets(buf, sizeof buf, fp) != NULL) n_lines++;
    rewind(fp);

    trades = malloc(n_lines * sizeof(Trade));
    if (trades == NULL) { perror("malloc"); fclose(fp); return 1; }

    size_t total_trades = 0;
    while (total_trades < MAX_TRADES && read_trades(fp, &trades[total_trades]))
        total_trades++;
    fclose(fp);

    if (start_at) wait_epoch(start_at);

    replay_run(trades, total_trades, SHORT_WINDOW, LONG_WINDOW, speed, 0,
               "FAST_RACE", /*slow*/ 0, /*led*/ use_led);

    free(trades);
    trades = NULL;
    return 0;
}
