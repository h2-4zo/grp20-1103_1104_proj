#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include "../timing.h"
#include "../led.h"
#include "stagec_open_trade.h"


// --------------------TEST3000 VALUES------------------------------------------------------

//dev_1M uses SMA windows of 35 and 200
#define SHORT_WINDOW 35
#define LONG_WINDOW 200

#define FILE_NAME "../csv_files/stress_full.csv"
// #define FILE_NAME "../csv_files/test20_grp20.csv"
// #define FILE_NAME "../csv_files/dev_1M_grp20.csv"
/* Struct-of-Arrays: one array per field instead of one struct per trade */
long long *ts_arr    = NULL;
long long *price_arr = NULL;
double    *qty_arr   = NULL;
int       *is_buy_arr = NULL;
int       *signal_arr = NULL;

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

int read_trades(FILE *fp, size_t i){
    char line[256];
    
    while (fgets(line, sizeof line, fp) !=NULL){    // check whether line is null

        char *save = line;
        char *tok;
        int field = 1;
        while ((tok = next_field(&save)) != NULL){


            if (field == 2){price_arr[i] = my_atofixed(tok);}     //price
            else if (field == 3){qty_arr[i] = my_atof(tok);}  //qty
            else if (field == 5){ts_arr[i] = my_atoll(tok);}  //time
            else if (field == 6){is_buy_arr[i] = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;}  //is_buy
            field++;
            
        }
        return 1;
    }
    return 0;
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

    ts_arr     = malloc(n_lines * sizeof *ts_arr);
    price_arr  = malloc(n_lines * sizeof *price_arr);
    qty_arr    = malloc(n_lines * sizeof *qty_arr);
    is_buy_arr = malloc(n_lines * sizeof *is_buy_arr);
    signal_arr = malloc(n_lines * sizeof *signal_arr);
    if (!ts_arr || !price_arr || !qty_arr || !is_buy_arr || !signal_arr) {
        perror("malloc"); fclose(fp); return 1;
    }
    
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

    while (total_trades < n_lines && read_trades(fp, total_trades)){
        total_trades++;
    }
    fclose(fp);

    long long * restrict ts      = ts_arr;
    long long * restrict price   = price_arr;
    double    * restrict qty     = qty_arr;
    int       * restrict signals = signal_arr;


    // start time
    start_time = now_ns();   

    for (size_t trade_count = 0; trade_count < total_trades; trade_count++) {

        //vwap function
        current_vwap = vwap((double)price[trade_count]/PRICE_SCALE, qty[trade_count], &pq_sum, &q_sum);
        vwap_checksum += current_vwap;

        //OHLC calculation function
        update_ohlc((double)price[trade_count]/PRICE_SCALE, ts[trade_count]);

        //SHORT SMA
        update_sma_running(price[trade_count], trade_count, short_prices, &short_sum, SHORT_WINDOW);         // UNCOMMENT THIS FOR RUNNING SMA CALCULATION

        //LONG SMA
        update_sma_running(price[trade_count], trade_count, long_prices, &long_sum, LONG_WINDOW);            // UNCOMMENT THIS FOR RUNNING SMA CALCULATION

        // Crossover: d exists from trade N_long onward, first signal at N_long + 1
        if (trade_count + 1 >= LONG_WINDOW) {
            // sign of d = sign of (short_sum/SHORT - long_sum/LONG), no division needed
            long long d = short_sum * LONG_WINDOW - long_sum * SHORT_WINDOW;
            int sig = 0;

            if (has_prev_d) {
                if      (prev_d <= 0 && d > 0) { sig = 1;  buy_count++;  }   // BUY
                else if (prev_d >= 0 && d < 0) { sig = -1; sell_count++; }   // SELL
            }
            signals[trade_count] = sig;
            prev_d = d;
            has_prev_d = 1;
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


    printf("\n=== Memory Comparison ===\n");
    size_t bytes_per_trade = sizeof *ts_arr + sizeof *price_arr + sizeof *qty_arr
                           + sizeof *is_buy_arr + sizeof *signal_arr;
    printf("SoA bytes per trade   : %zu bytes (AoS sizeof(Trade) = %zu)\n", bytes_per_trade, sizeof(Trade));
    printf("malloc'd (n_lines)    : %.2f MB\n", (double)n_lines * bytes_per_trade / (1024.0*1024.0));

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

    free(ts_arr); free(price_arr); free(qty_arr); free(is_buy_arr); free(signal_arr);
    return 0;

}