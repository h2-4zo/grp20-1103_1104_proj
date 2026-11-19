#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "timing.h"
// #include "led_updated.h"
#include "led_mainboard.h"
#include "replay.h"
#include "open_trades_fp.h"
#include "rivalbot.h"

#define DRAW_EVERY_NS   100000000ULL   /* redraw the status block every 100 ms of wall time */
#define RIVAL_R_NS      1000.0         /* standard rival reaction time: 1 us                 */
#define MAX_SIGNALS     200000

/* busy-wait until now_ns() >= target_ns. If already past, return at once (= we are behind). */
static void wait_until(uint64_t target_ns)
{
    while (now_ns() < target_ns) { /* spin */ }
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
 *   slow    : 1 = Version 0 style work (naive re-summed SMA), 0 = fast running-sum SMA
 *   use_led : 1 = drive the Pi LED on each signal (fastest version only)
 *   label   : used in the display AND in the rival_<label>.dat file name (no spaces!)
 */
void replay_run(Trade *trades, size_t n, int short_w, int long_w, double speed,
                long long max_sim_us, const char *label, int verbose,
                int slow, int use_led)
{
    (void)verbose;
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
    double  last_px = 0.0, vwap_checksum=0.0;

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

        /* ---------------- timed work: the "same work as the benchmark" ---------------- */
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
        /* ------------------------------------------------------------------------------ */

        uint64_t done_ns = now_ns();
        int64_t lag  = (int64_t)(woke_ns - release_ns);   /* backlog: how far behind the clock */
        if (lag < 0) lag = 0;
        int64_t proc = (int64_t)(done_ns - woke_ns);      /* pure processing time */
        int64_t latency = lag + proc;                     /* release -> decision */

        lat_sum_ns += (double)latency;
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



    /* final frame, then summary below it */
    draw_status(label, (long long)((end - start) / 1000.0 * speed), processed, n, 0,
                lag_max_ns, buy_count, sell_count, rival_pnl(RIVAL_R_NS, NULL, NULL),
                last_sig, last_px);
    printf("\n--- summary: %s ---\n", label);
    printf("Trades replayed   : %zu\n", processed);
    printf("Wall time         : %.3f s\n", (double)(end - start) / 1e9);
    printf("Avg processing    : %.1f ns\n", processed ? proc_sum_ns / processed : 0.0);
    printf("Worst processing  : %lld ns\n", (long long)proc_max_ns);
    printf("Avg latency       : %.1f ns\n", processed ? lat_sum_ns / processed : 0.0);
    printf("Worst latency     : %lld ns\n", (long long)lat_max_ns);
    printf("Max lag           : %.3f ms\n", (double)lag_max_ns / 1e6);

    printf("\n=== Execution Results ===\n");
    printf("Processed Trades : %zu\n", n);
    printf("BUY Signals      : %d\n", buy_count);
    printf("SELL Signals     : %d\n", sell_count);
    printf("Final VWAP       : %.8f\n", q_sum > 0.0 ? pq_sum / q_sum : 0.0);
    printf("VWAP Checksum    : %.8f\n", vwap_checksum);
    printf("Total OHLC Bars  : %d\n", num_bars);
    printf("OHLC Checksum    : %.8f\n", ohlc_checksum);
    // printf("Total Time       : %.4f ms\n", elapsed_ms);
    // printf("Avg Time/Trade  : %.2f ns\n", latency_per_trade_ns);

    // printf("\n=== Memory Comparison ===\n");
    // printf("sizeof(Trade)         : %zu bytes\n", sizeof(Trade));
    // printf("Fixed array (MAX)     : %.2f MB\n", (double)MAX_TRADES * sizeof(Trade) / (1024.0*1024.0));
    // printf("malloc'd (n_lines)    : %.2f MB\n", (double)n_lines * sizeof(Trade) / (1024.0*1024.0));    // speed multiplier



    rival_report(label);                      /* P&L at R=1us + writes rival_<label>.dat sweep */

    if (use_led) { led_off(LED_GREEN); led_off(LED_RED); led_cleanup(); }
    rival_free();
    free(short_prices);
    free(long_prices);
}
