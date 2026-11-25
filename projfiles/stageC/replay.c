#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "../timing.h"
#include "replay.h"
#include "stagec_open_trade.h"

#define SHORT_W 35
#define LONG_W  200


// /* ------------------------------------------------------------------
//  * wait_until: block until now_ns() >= target_ns.
//  *  - far away  -> sleep (saves CPU, but sleep is only ms-accurate)
//  *  - close     -> spin on the clock (microsecond-accurate)
//  *  - already past target -> return at once (we are behind = lag)
//  * ------------------------------------------------------------------ */
// static void wait_until(uint64_t target_ns)
// {
//     for (;;) {
//         uint64_t now = now_ns();
//         if (now >= target_ns) return;

//         uint64_t remaining = target_ns - now;
//         if (remaining > 20000000ULL) {      /* only sleep if more than 20 ms away */
//             sleep_ms((int)((remaining - 15000000ULL) / 1000000ULL));
//         }
//         // if (remaining > 2000000ULL) {
//         //     /* sleep for all but the last ~1 ms, then spin the rest */
//         //     sleep_ms((unsigned)((remaining - 1000000ULL) / 1000000ULL));
//         // }
//         /* else: busy-wait by looping again */
//     }
// }

/* ------------------------------------------------------------------
 * wait_until: busy-wait until now_ns() >= target_ns.
 * No sleep: the OS scheduler never delays our wake-up, so the release
 * time is hit to within the cost of one clock read.
 * If target_ns is already in the past we return at once (= lag).
 * ------------------------------------------------------------------ */
static void wait_until(uint64_t target_ns)
{
    while (now_ns() < target_ns) {
        /* spin */
    }
}

/* ------------------------------------------------------------------
 * replay_run: paced replay of an in-memory trade array.
 * ------------------------------------------------------------------ */
void replay_run(Trade *trades, size_t n, int short_w, int long_w, double speed,
                long long max_sim_us, const char *label, int verbose)
{
    if (trades == NULL || n == 0 || speed <= 0.0) return;

    reset_engine_state();               /* clear globals from earlier runs */

    /* indicator state (same as main.c) */
    double pq_sum = 0.0, q_sum = 0.0;
    long long short_sum = 0, long_sum = 0;
    if (short_w != SHORT_W || long_w != LONG_W) {      /* guard against a mismatch */
    fprintf(stderr, "replay_run: windows must be %d and %d\n", SHORT_W, LONG_W);
    return;
    }
    long long short_prices[SHORT_W] = {0};
    long long long_prices[LONG_W]   = {0};
    /* statistics */
    double   lat_sum_ns = 0.0;          /* release -> decision done */
    int64_t  lat_max_ns = 0;
    int64_t  lag_max_ns = 0;
    size_t   processed  = 0;
    long long next_report_us = 60LL * 1000000LL;   /* print every sim minute */
    double  proc_sum_ns = 0.0;
    int64_t proc_max_ns = 0;

    printf("\n=== REPLAY: %s (speed x%.0f) ===\n", label, speed);

    long long ts0 = trades[0].ts;
    uint64_t start = now_ns();          /* wall-clock origin of the replay */

    for (size_t i = 0; i < n; i++) {
        long long delta_us = trades[i].ts - ts0;   /* market time elapsed */
        if (delta_us < 0) delta_us = 0;            /* guard: out-of-order ts */
        if (max_sim_us > 0 && delta_us > max_sim_us) break;

        /* release time = start + delta / speed  (us -> ns: x1000) */
        uint64_t release_ns = start + (uint64_t)((double)delta_us * 1000.0 / speed);

        wait_until(release_ns);
        uint64_t woke_ns = now_ns();        /* NEW: right after the wait */

        /* ---------- process the trade (same work as the benchmark) ---------- */
        trades[i].signal = 0;
        double price = (double)trades[i].price / PRICE_SCALE;

        vwap(price, trades[i].qty, &pq_sum, &q_sum);
        update_ohlc(price, trades[i].ts);
        update_sma_running(trades[i].price, (int)i, short_prices, &short_sum, short_w);
        update_sma_running(trades[i].price, (int)i, long_prices,  &long_sum,  long_w);
        if (i + 1 >= (size_t)long_w)
            signal_check(short_sum, long_sum, short_w, long_w, &trades[i].signal);


        uint64_t done_ns = now_ns();
        int64_t lag  = (int64_t)(woke_ns - release_ns);   /* lateness / backlog */
        int64_t proc = (int64_t)(done_ns - woke_ns);      /* pure processing time */
        int64_t latency = lag + proc;                     /* release -> decision */
        if (lag < 0) lag = 0;               /* woke marginally early: treat as on time */
        latency = lag + proc;               /* recompute with the clamped lag */
        if (latency < 0) latency = 0;

        lat_sum_ns  += (double)latency;
        proc_sum_ns += (double)proc;
        if (latency > lat_max_ns)  lat_max_ns  = latency;
        if (proc    > proc_max_ns) proc_max_ns = proc;
        if (lag     > lag_max_ns)  lag_max_ns  = lag;
        /* ------------------------------------------------------------------- */

        // /* latency = how long after its release time the decision was ready.
        //  * If we are behind the clock this includes the queueing delay (lag). */
        // int64_t latency = (int64_t)(done_ns - release_ns);
        // if (latency < 0) latency = 0;
        // lat_sum_ns += (double)latency;
        // if (latency > lat_max_ns) lat_max_ns = latency;

        // /* lag = how far the wall clock is past this trade's release time,
        //  * measured before processing it */
        // int64_t lag = (int64_t)(done_ns - release_ns);
        // if (lag > lag_max_ns) lag_max_ns = lag;

        processed++;

        if (trades[i].signal != 0) {
            /* hook for task 3: led_on(LED_GREEN/RED) and coloured print */
            if (verbose)
                printf("  [%lld s] %s at %.2f\n", delta_us / 1000000LL,
                       trades[i].signal > 0 ? "BUY " : "SELL", price);
        }

        // if (delta_us >= next_report_us) {
        //     printf("  sim %5lld s | trades %zu | lag now %.3f ms | BUY %d SELL %d\n",
        //            delta_us / 1000000LL, processed,
        //            (double)lag / 1e6, buy_count, sell_count);
        //     next_report_us += 60LL * 1000000LL;
        // }
    }

    uint64_t end = now_ns();

    printf("--- summary: %s ---\n", label);
    printf("Trades replayed   : %zu\n", processed);
    printf("Wall time         : %.3f s\n", (double)(end - start) / 1e9);
    printf("BUY / SELL        : %d / %d\n", buy_count, sell_count);
    printf("Avg processing    : %.1f ns\n", processed ? proc_sum_ns / processed : 0.0);
    printf("Worst processing  : %lld ns\n", (long long)proc_max_ns);
    printf("Avg latency       : %.1f ns\n", processed ? lat_sum_ns / processed : 0.0);
    printf("Worst latency     : %lld ns\n", (long long)lat_max_ns);
    printf("Max lag           : %.3f ms\n", (double)lag_max_ns / 1e6);
    printf("Final VWAP        : %.8f\n", q_sum > 0.0 ? pq_sum / q_sum : 0.0);

}
