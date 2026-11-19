#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include "timing.h"
#include "led.h"
#include "open_trades_fp.h"



// --------------------TEST3000 VALUES------------------------------------------------------

//dev_1M uses SMA windows of 35 and 200
#define SHORT_WINDOW 35
#define LONG_WINDOW 200

#define FILE_NAME "../csv_files/stress_full.csv"
// #define FILE_NAME "../csv_files/dev_1M_grp20.csv"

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


int read_trades(FILE *fp, long long *ts, long long *price, double *qty, int *is_buy){
    char line[256];
    
    while (fgets(line, sizeof line, fp) !=NULL){// check whether line is null
        char *save = line;
        char *tok;
        int field = 1;
        while ((tok = next_field(&save)) != NULL){

            if (field == 2){*price = my_atofixed(tok);}     //price
            else if (field == 3){*qty = my_atof(tok);}  //qty
            else if (field == 5){*ts = my_atoll(tok);}  //time

            else if (field == 6){*is_buy = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;}  //is_buy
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

    // if (!plot_init()) { fclose(fp); return 1; }

    long long t;    // time in ms
    long long p;       // price
    double q;       // quantity
    int is_buy;     // is_buy

    double current_vwap;
    double vwap_checksum=0;

    // Number of trades processed
    long int trade_count = 1;

    //VWAP sum of pq and sum of q
    double pq_sum = 0, q_sum = 0;

    // Running sums
    long long short_sum = 0, long_sum = 0;

    // Calculated SMA values
    // double short_sma = 0.0, long_sma = 0.0;

    // Circular arrays for storing recent prices
    long long short_prices[SHORT_WINDOW] = {0}, long_prices[LONG_WINDOW] = {0};


    // start time
    start_time = now_ns();   


    while (read_trades(fp, &t, &p, &q, &is_buy)){
        //vwap function
        current_vwap = vwap((double)p/PRICE_SCALE,q, &pq_sum, &q_sum);
        vwap_checksum += current_vwap;


        update_ohlc((double)p/PRICE_SCALE, t);

        //SHORT SMA
        update_sma_running(p, trade_count, short_prices, &short_sum, SHORT_WINDOW);         // UNCOMMENT THIS FOR RUNNING SMA CALCULATION
        // update_sma_static(p, trade_count, short_prices, &short_sum, SHORT_WINDOW);       // UNCOMMENT THIS FOR STATIC SMA CALCULATION
        // if (trade_count >= SHORT_WINDOW) short_sma = short_sum / SHORT_WINDOW;

        //LONG SMA
        update_sma_running(p, trade_count, long_prices, &long_sum, LONG_WINDOW);            // UNCOMMENT THIS FOR RUNNING SMA CALCULATION
        // update_sma_static(p, trade_count, long_prices, &long_sum, LONG_WINDOW);          // UNCOMMENT THIS FOR STATIC SMA CALCULATION
        // if (trade_count >= LONG_WINDOW)  long_sma  = long_sum  / LONG_WINDOW;

        int signal = 0; // 0 = NONE, 1 = BUY, -1 = SELL

        // Crossover logic starts once LONG_WINDOW is full

        if (trade_count >= LONG_WINDOW) {
            signal_check(short_sum, long_sum, SHORT_WINDOW, LONG_WINDOW, &signal);

            // GNUPlot write to signals.dat
            // plot_write(trade_count, p, short_sma, long_sma, signal);
        }

        trade_count++;
    }

    // end time
    end_time = now_ns();
    
    if (ohlc_trades > 0) save_ohlc_bar();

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

    long processed = trade_count - 1;   // trade_count starts at 1, so it ends at N+1

    if (processed > 0) {
        latency_per_trade_ns = (double)(end_time - start_time) / processed;
    }

    printf("=== Execution Results ===\n");
    printf("Processed Trades : %ld\n", processed);
    printf("BUY Signals      : %d\n", buy_count);
    printf("SELL Signals     : %d\n", sell_count);
    printf("Final VWAP       : %.8f\n", q_sum > 0.0 ? pq_sum / q_sum : 0.0);

    printf("VWAP Checksum    : %.8f\n", vwap_checksum);
    printf("Total OHLC Bars  : %d\n", num_bars);
    printf("OHLC Checksum    : %.8f\n", ohlc_checksum);
    printf("Total Time       : %.4f ms\n", elapsed_ms);
    printf("Avg Time/Trade  : %.2f ns\n", latency_per_trade_ns);
    printf("Trades per second : %.0f\n", elapsed_ms > 0 ? processed / (elapsed_ms / 1000.0) : 0.0);

    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    #ifdef __APPLE__
    printf("Peak memory (RSS) : %.1f MB\n", ru.ru_maxrss / (1024.0 * 1024.0));
    #else
    printf("Peak memory (RSS) : %.1f MB\n", ru.ru_maxrss / 1024.0);
    #endif



    // //Total Trade Count
    // printf("\nTotal Trade Count: %ld", trade_count-1);

    // //Signal Sumary
    // printf("\n--- Signal Summary ---\n");
    // printf("Total BUY Signals: %d\n", buy_count);
    // printf("Total SELL Signals: %d\n", sell_count);

    // //VWAP Summary
    // printf("\nfinal VWAP: %.8f\n", current_vwap);

    // //SMA Summary
    // printf("Final Short SMA: %.8f\n", short_sma);
    // printf("Final Long SMA: %.8f\n", long_sma);
    // printf("OHLC bars: %d\n", num_bars);
    
    // printf("Amount of time taken: %.3f ms\n\n", (long long)(end-start) / 1e6);


    //OHLC text file generation
    // write_all_ohlc();
    // printf("Generated ohlc.txt\n");


    return 0;

}