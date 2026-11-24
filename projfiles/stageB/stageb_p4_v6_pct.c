#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include "../timing.h"
#include "../led.h"
#include "stagec_open_trade.h"
#include <math.h>

#ifndef BATCH
#define BATCH 1   /* trades per timed group; 1 = true per-trade latency */
#endif

// --------------------TEST3000 VALUES------------------------------------------------------

//dev_1M uses SMA windows of 35 and 200
#define SHORT_WINDOW 35
#define LONG_WINDOW 200

#define FILE_NAME "../csv_files/stress_full.csv"
// #define FILE_NAME "../csv_files/test20_grp20.csv"
// #define FILE_NAME "../csv_files/dev_1M_grp20.csv"
Trade *trades_global = NULL;

// --------------------------------------------------------------------------

// #define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */


// --------------------------------------------------------------------------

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

int read_trades(FILE *fp, Trade *tr){
    char line[256];
    
    while (fgets(line, sizeof line, fp) !=NULL){    // check whether line is null

        char *save = line;
        char *tok;
        int field = 1;
        while ((tok = next_field(&save)) != NULL){


            if (field == 2){tr->price = my_atofixed(tok);}     //price
            else if (field == 3){tr->qty = my_atof(tok);}  //qty
            else if (field == 5){tr->ts = my_atoll(tok);}  //time
            else if (field == 6){tr->is_buy = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;}  //is_buy
            field++;
            
        }
        return 1;
    }
    return 0;
}

static int cmp_u64(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

/* nearest-rank percentile of a sorted array */
static uint64_t percentile(const uint64_t *sorted, size_t n, double p)
{
    size_t rank = (size_t)ceil(p / 100.0 * (double)n);   /* 1-based */
    if (rank < 1) rank = 1;
    if (rank > n) rank = n;
    return sorted[rank - 1];
}

/* cost of one now_ns() call, and the smallest step the timer can show */
static void calibrate_timer(double *cost_ns, uint64_t *tick_ns)
{
    enum { N = 1000000 };
    volatile uint64_t sink = 0;
    uint64_t prev = now_ns(), start = prev, step = UINT64_MAX;
    for (int i = 0; i < N; i++) {
        uint64_t cur = now_ns();
        if (cur != prev && cur - prev < step) step = cur - prev;
        prev = cur;
        sink += cur;
    }
    (void)sink;
    *cost_ns = (double)(prev - start) / N;
    *tick_ns = step;
}

// --------------------------------------------------------------------------


int main(void)
{
uint64_t start_time, end_time;
    // open_trades(FILE_NAME);     // OLD CODE

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL){perror(FILE_NAME); return 1;}

    // Count lines so we know how many trades to allocate
    size_t n_lines = 0;
    char buf[256];
    while (fgets(buf, sizeof buf, fp) != NULL) n_lines++;
    rewind(fp);

    trades_global = malloc(n_lines * sizeof(Trade));
    if (trades_global == NULL) { perror("malloc"); fclose(fp); return 1; }
    
    // VWAP calculation variables
    double current_vwap;
    double vwap_checksum=0;

    // VWAP sum of pq and sum of q
    double pq_sum = 0, q_sum = 0;

    // Number of trades processed
    size_t total_trades = 0;

    // Running sums
    long long short_sum = 0.0, long_sum = 0.0;

    // Previous crossover difference (signed), for BUY/SELL detection
    long long prev_d = 0;
    int has_prev_d = 0;

    // Circular arrays for storing recent prices
    long long short_prices[SHORT_WINDOW] = {0}, long_prices[LONG_WINDOW] = {0};

    while (total_trades < n_lines && read_trades(fp, &trades_global[total_trades])){
        total_trades++;
    }
    fclose(fp);

    Trade * restrict trades = trades_global;

    size_t n_samples = 0;
    uint64_t *lat = malloc((total_trades / BATCH + 1) * sizeof *lat);
    if (lat == NULL) { perror("malloc"); return 1; }


    // start time
    start_time = now_ns();   

    uint64_t t_prev = start_time;

    for (size_t trade_count = 0; trade_count < total_trades; trade_count++) {

        //vwap function
        current_vwap = vwap((double)trades[trade_count].price/PRICE_SCALE,trades[trade_count].qty, &pq_sum, &q_sum);
        vwap_checksum += current_vwap;

        //OHLC calculation function
        update_ohlc((double)trades[trade_count].price/PRICE_SCALE, trades[trade_count].ts);

        //SHORT SMA
        update_sma_running(trades[trade_count].price, trade_count, short_prices, &short_sum, SHORT_WINDOW);         // UNCOMMENT THIS FOR RUNNING SMA CALCULATION

        //LONG SMA
        update_sma_running(trades[trade_count].price, trade_count, long_prices, &long_sum, LONG_WINDOW);            // UNCOMMENT THIS FOR RUNNING SMA CALCULATION

        // Crossover: d exists from trade N_long onward, first signal at N_long + 1
        if (trade_count + 1 >= LONG_WINDOW) {
            // sign of d = sign of (short_sum/SHORT - long_sum/LONG), no division needed
            long long d = short_sum * LONG_WINDOW - long_sum * SHORT_WINDOW;
            int sig = 0;

            if (has_prev_d) {
                if      (prev_d <= 0 && d > 0) { sig = 1;  buy_count++;  }   // BUY
                else if (prev_d >= 0 && d < 0) { sig = -1; sell_count++; }   // SELL
            }
            trades[trade_count].signal = sig;
            prev_d = d;
            has_prev_d = 1;
        }

        if ((trade_count + 1) % BATCH == 0) {
            uint64_t t_now = now_ns();
            lat[n_samples++] = t_now - t_prev;
            t_prev = t_now;
        }
    }

    // end time
    end_time = now_ns();



    if (ohlc_trades > 0) save_ohlc_bar();

    double ohlc_checksum = 0.0;

    for (int i = 0; i < num_bars; i++) {
        ohlc_checksum += bars[i].open;
        ohlc_checksum += bars[i].high;
        ohlc_checksum += bars[i].low;
        ohlc_checksum += bars[i].close;
    }

    double elapsed_ms = (double)(end_time - start_time) / 1e6;
    double latency_per_trade_ns = 0.0;

    if (total_trades > 0) {
        latency_per_trade_ns = (double)(end_time - start_time) / total_trades;
    }

    printf("=== Execution Results ===\n");
    printf("Processed Trades : %zu\n", total_trades);
    printf("BUY Signals      : %d\n", buy_count);
    printf("SELL Signals     : %d\n", sell_count);
    printf("Final VWAP       : %.8f\n", q_sum > 0.0 ? pq_sum / q_sum : 0.0);

    printf("VWAP Checksum    : %.8f\n", vwap_checksum);
    printf("Total OHLC Bars  : %d\n", num_bars);
    printf("OHLC Checksum    : %.8f\n", ohlc_checksum);
    printf("Total Time       : %.4f ms\n", elapsed_ms);
    printf("Avg Time/Trade  : %.2f ns\n", latency_per_trade_ns);
    printf("Trades per second : %.0f\n", elapsed_ms > 0 ? total_trades / (elapsed_ms / 1000.0) : 0.0);

    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    #ifdef __APPLE__
    printf("Peak memory (RSS) : %.1f MB\n", ru.ru_maxrss / (1024.0 * 1024.0));
    #else
    printf("Peak memory (RSS) : %.1f MB\n", ru.ru_maxrss / 1024.0);
    #endif

        double cost_ns; uint64_t tick_ns;
    calibrate_timer(&cost_ns, &tick_ns);

    qsort(lat, n_samples, sizeof *lat, cmp_u64);
    double lat_sum = 0.0;
    for (size_t i = 0; i < n_samples; i++) lat_sum += (double)lat[i];

    printf("\n=== Latency per trade (timed in groups of %d) ===\n", BATCH);
    printf("Samples           : %zu\n", n_samples);
    printf("Timer cost        : %.1f ns per call\n", cost_ns);
    printf("Timer step        : %llu ns\n", (unsigned long long)tick_ns);
    printf("Mean              : %.2f ns\n", lat_sum / n_samples / BATCH);
    printf("p50 (median)      : %.2f ns\n", (double)percentile(lat, n_samples, 50.0) / BATCH);
    printf("p99               : %.2f ns\n", (double)percentile(lat, n_samples, 99.0) / BATCH);
    printf("Max               : %.2f ns\n", (double)lat[n_samples - 1] / BATCH);


    printf("\n=== Memory Comparison ===\n");
    printf("sizeof(Trade)         : %zu bytes\n", sizeof(Trade));
    printf("Fixed array (MAX)     : %.2f MB\n", (double)MAX_TRADES * sizeof(Trade) / (1024.0*1024.0));
    printf("malloc'd (n_lines)    : %.2f MB\n", (double)n_lines * sizeof(Trade) / (1024.0*1024.0));

    // // Stage C - Replay functionality
    // // replay_run(trades, total_trades, 1.0,    600LL * 1000000LL, "REAL TIME (10 min)", 1);
    // // replay_run(trades, total_trades, 100.0,  0, "100x full day",  0);
    // // replay_run(trades, total_trades, 1000.0, 0, "1000x full day", 0);
    // double speed = (argc > 1) ? atof(argv[1]) : 1000.0;        // speed multiplier
    // long long max_sim_s = (argc > 2) ? atoll(argv[2]) : 0;     // 0 = whole file
    // int verbose = (argc > 3) ? atoi(argv[3]) : 0;      // 1 = signals, colour and LED
    // // start time
    // replay_start_time = now_ns();  
    // replay_run(trades, total_trades, SHORT_WINDOW, LONG_WINDOW, speed, max_sim_s * 1000000LL, "replay", verbose);
    // replay_end_time = now_ns(); 
    // double replay_elapsed_s = (double)(replay_end_time - replay_start_time) / 1e9;

    // printf("Replay Time       : %.4f s\n", replay_elapsed_s);

        free(lat);
    free(trades);
    trades = NULL;
    return 0;

}