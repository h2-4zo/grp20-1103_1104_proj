#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "timing.h"
#include "led.h"
#include "open_trades.h"
#include <math.h>

// --------------------TEST20 VALUES------------------------------------------------------


// Test20 uses SMA windows of 3 and 5
#define SHORT_WINDOW 35
#define LONG_WINDOW 200

#define FILE_NAME "../csv_files/dev_1M_grp20.csv"
#define MAX_TRADES 12000000UL
#define PRICE_SCALE 100000000LL

typedef struct {
    long long ts_us;
    long long price;
    double qty;
    int is_buy;
    signed char signal;
} Trade;

static Trade trades[MAX_TRADES];
// FILE *plot_file = NULL;

// --------------------------------------------------------------------------

// #define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */

// --------------------------------------------------------------------------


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


int read_trade(FILE *fp, long long *ts, double *price, double *qty, int *is_buy){
    char line[256];
    
    while (fgets(line, sizeof line, fp) !=NULL){                    // check whether line is null

        char *tok = strtok(line, ",\n");
        int field = 1;
        while (tok != NULL){

            // COMPARE C LIBRARY ATOF AND MY OWN ATOF/ATOLL
            
            // if (field == 2){*price = atof(tok);}       //price
            // else if (field == 3){*qty = atof(tok);}  //qty
            // else if (field == 5){*ts = atoll(tok);}  //time

            if (field == 2){*price = my_atof(tok);}       //price
            else if (field == 3){*qty = my_atof(tok);}  //qty
            else if (field == 5){*ts = my_atoll(tok);}  //time

            else if (field == 6){*is_buy = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;}  //is_buy
            field++;
            tok = strtok(NULL, ",\n");
            
        }
        return 1;
        

        //-----------------------------OLD SSCANF----------------------------------------------------
        // if (sscanf(line, "%*lld,%lf,%lf,%*lf,%lld,%15[^,]",         // reading line by line
        //             price, qty, ts, maker)==4){                     // reading line by line
        //     *is_buy = (maker[0] == 'F' || maker[0] == 'f') ? 1 : 0;
        //     return 1;
        // }

        //-----------------------------OLD SSCANF----------------------------------------------------

    }
    return 0;
}



int main(void)
{
    int buy_count = 0;
    int sell_count = 0;
    // open_trades(FILE_NAME);     // OLD CODE

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL){perror(FILE_NAME); return 1;}

    //if (!plot_init()) { fclose(fp); return 1; }

    printf("%-8s %16s %16s %-6s %16s %16s %16s %-6s\n",
        "trade", "price", "qty", "is_buy", "VWAP", "SMA_short", "SMA_long", "signal");


    long long t;
    double p;
    double q;
    int is_buy;

    // // Number of trades processed
    // int trade_count = 1;

    //VWAP sum of pq and sum of q
    double pq_sum = 0, q_sum = 0;



    // STAGE B: Step 3 - Load all trades into memory
    size_t total_trades = 0;

    while (read_trade(fp, &t, &p, &q, &is_buy)) {

        if (total_trades >= MAX_TRADES) {
            printf("Error: Too many trades!\n");
            fclose(fp);
            return 1;
        }

        trades[total_trades].ts_us = t;
        trades[total_trades].price = llround(p * PRICE_SCALE);
        trades[total_trades].qty = q;
        trades[total_trades].is_buy = is_buy;

        total_trades++;
    }

    printf("Loaded %zu trades into memory\n", total_trades);

    // STAGE B: Step 4 - Process trades from memory
    long long short_fixed_sum = 0;
    long long long_fixed_sum = 0;
    int prev_above;
    int has_prev_fixed_diff = 0;
    int signal = 0;

    long long start_ns = now_ns();

    // iterate through the trade struct
    for (size_t trade_count = 0; trade_count < total_trades; trade_count++) {

        t = trades[trade_count].ts_us;
        p = (double)trades[trade_count].price / PRICE_SCALE;
        q = trades[trade_count].qty;
        is_buy = trades[trade_count].is_buy;

        //vwap function
        double current_vwap = vwap(p, q, &pq_sum, &q_sum);

        update_ohlc(p, t);

        // FIXED-POINT RUNNING-SUM SMA

        // Get the fixed-point price stored as long long
        long long fixed_price = trades[trade_count].price;

        // Add the newest price
        short_fixed_sum += fixed_price;
        long_fixed_sum += fixed_price;

        // Remove the oldest price from short window
        if (trade_count + 1 >= SHORT_WINDOW) {
            short_fixed_sum -= trades[trade_count - SHORT_WINDOW].price;
        }

        // Remove the oldest price from long window
        if (trade_count + 1 >= LONG_WINDOW) {
            long_fixed_sum -= trades[trade_count - LONG_WINDOW].price;
        }
            
        // ===== FIXED-POINT BUY / SELL CROSSOVER =====

        if (trade_count + 1 == LONG_WINDOW){
            prev_above = 0;
        }
        else if (trade_count + 1 >= LONG_WINDOW) {
            long long current_diff = short_fixed_sum * LONG_WINDOW - long_fixed_sum * SHORT_WINDOW;
            int above = (current_diff > 0);

            // NEW CODE COMPARING T/F VALUES, T IF DELTA IS > 0, ELSE F
            if (has_prev_fixed_diff) {
                if (!prev_above && above){
                    signal = 1;  // BUY
                    buy_count++;
                }
                else if (prev_above && !above){
                    signal = -1; // SELL
                    sell_count++;
                }
                else {
                    signal = 0;
                }
            }

            prev_above = above;
            has_prev_fixed_diff = 1;
        }

            // OLD CODE COMPARING DELTA VALUES INSTEAD OF T/F VALUES
                // if (prev_fixed_diff <= 0 && current_diff > 0) {
                //     signal = 1;  // BUY
                //     buy_count++;
                // }
                // else if (prev_fixed_diff >= 0 && current_diff < 0) {
                //     signal = -1; // SELL
                //     sell_count++;
                // }

            // prev_fixed_diff = current_diff;
            // has_prev_fixed_diff = 1;
    
        // Store signal for printing later
            // Store signal for printing later
        trades[trade_count].signal = signal;

    } // End of processing for loop

// END TIMER
    long long end_ns = now_ns();

    // Calculate processing time
    double elapsed_ms = (end_ns - start_ns) / 1000000.0;


    // Print all BUY and SELL signals
    printf("\n--- FIXED-POINT BUY / SELL SIGNALS ---\n");

    for (size_t i = 0; i < total_trades; i++) {

        if (trades[i].signal != 0) {

            printf("Trade %zu: %s Price: %.8f\n",
                i + 1,
                trades[i].signal == 1 ? "BUY" : "SELL",
                (double)trades[i].price / PRICE_SCALE);
        }
    }

    fclose(fp);
    if (ohlc_trades > 0) save_ohlc_bar();

    //Signal Sumary
    printf("\n--- Signal Summary ---\n");
    printf("Total BUY Signals: %d\n", buy_count);
    printf("Total SELL Signals: %d\n", sell_count);

    printf("Processing time: %.3f ms\n", elapsed_ms);


    //print_all_ohlc();

    // plot into signals.png
    return 0;


    

    // -----------------------------OLD CODE------------------------------

    // while (next_trade()) {
    //     double p = trade_price();
    //     double q = trade_qty();

    //     //vwap function
    //     double current_vwap = vwap(p,q);

    //     long long t = trade_time();
    //     update_ohlc(p, t);

    //     //sma function
    //     update_sma(p);

    //     int signal = 0; // 0 = NONE, 1 = BUY, -1 = SELL

    //     // Crossover logic starts once LONG_WINDOW is full
    //     if (trade_count >= LONG_WINDOW) {
    //         double current_d = short_sma - long_sma;

    //         if (has_prev_d) {
    //             if (prev_d <= 0.0 && current_d > 0.0) {
    //                 signal = 1; // BUY
    //                 buy_count++;
    //             } 
    //             else if (prev_d >= 0.0 && current_d < 0.0) {
    //                 signal = -1; // SELL
    //                 sell_count++;
    //             }
    //         }

    //         // Save current d_t for the next trade iteration
    //         prev_d = current_d;
    //         has_prev_d = 1;
    //     }

    //     // GNUPlot write to signals.dat
    //     if (count >= LONG_WINDOW) {
    //         plot_write(trade_count, p, short_sma, long_sma, signal);
    //     }

    //     // printf("trade\tprice\t\tqty\t\tVWAP\t\tSMA_3\t\tSMA_5\t\tsignal\n");
    //     printf("%-8d %16.8f %16.8f %-8d %16.8f %16.8f %16.8f %-6s\n",
    //         trade_count, 
    //         p, 
    //         q, 
    //         is_buy,
    //         current_vwap, 
    //         short_sma, 
    //         long_sma, 
    //         signal == 1 ? "BUY" : signal == -1 ? "SELL" : " ");

    // }

    // close_trades();

    // if (ohlc_trades > 0) save_ohlc_bar();

    // //Signal Sumary
    // printf("\n--- Signal Summary ---\n");
    // printf("Total BUY Signals: %d\n", buy_count);
    // printf("Total SELL Signals: %d\n", sell_count);

    // print_all_ohlc();

    // //plot into signals.png
    // return plot_finish() ? 0 : 1;

    // return 0;

    // -----------------------------END OF OLD CODE------------------------------

}