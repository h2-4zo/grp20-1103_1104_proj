#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "stagec_test.h"



OHLCBar bars[MAX_BARS];         
int num_bars = 0;
int ohlc_trades = 0;

// ohlc state
long long ohlc_second = -1;
double ohlc_open = 0.0, ohlc_high = 0.0, ohlc_low = 0.0, ohlc_close = 0.0;

int above = 0;
int prev_above = 0;
int has_prev_d = 0; // Tracks if previous d_t exists
int buy_count = 0;
int sell_count = 0;


/* Store the bar that has just finished */
void save_ohlc_bar(void)
{
    if (num_bars >= MAX_BARS) {
        fprintf(stderr, "Too many OHLC bars, dropping the rest\n");
        return;
    }
    bars[num_bars].second = ohlc_second;
    bars[num_bars].open   = ohlc_open;
    bars[num_bars].high   = ohlc_high;
    bars[num_bars].low    = ohlc_low;
    bars[num_bars].close  = ohlc_close;
    bars[num_bars].trades = ohlc_trades;
    num_bars++;
}

/* Print every saved bar as a table */
void write_all_ohlc(void)
{
    FILE *of = fopen("./files/ohlc.txt", "w");
    if (of != NULL) {
        for (int i = 0; i < num_bars; i++)
            fprintf(of, "%lld %.8f %.8f %.8f %.8f %d\n",
                    bars[i].second, bars[i].open, bars[i].high,
                    bars[i].low, bars[i].close, bars[i].trades);
        fclose(of);
    }

}

/* Update the one-second bar with a new trade */
void update_ohlc(double price, long long time_us)
{
    long long sec = time_us / 1000000;      /* integer division drops the microseconds */

    if (ohlc_trades > 0 && sec == ohlc_second) {
        /* same second: update the running bar */
        if (price > ohlc_high) ohlc_high = price;
        if (price < ohlc_low)  ohlc_low  = price;
        ohlc_close = price;
        ohlc_trades++;
    } else {
        /* new second: finish the old bar, then start a new one */
        if (ohlc_trades > 0) save_ohlc_bar();   
        ohlc_second = sec;
        ohlc_open = ohlc_high = ohlc_low = ohlc_close = price;
        ohlc_trades = 1;
    }
}

/* Print every saved bar as a table */
void print_all_ohlc(void)
{
    printf("\nOne-second OHLC bars (second = time / 1,000,000)\n");
    printf("%-12s %-15s %-15s %-15s %-15s %s\n",
           "second", "open", "high", "low", "close", "trades");
    for (int i = 0; i < num_bars; i++) {
        printf("%-12lld %-15.8f %-15.8f %-15.8f %-15.8f %d\n",
               bars[i].second, bars[i].open, bars[i].high,
               bars[i].low, bars[i].close, bars[i].trades);
    }
}


void signal_check(long long short_sum, long long long_sum, int short_w, int long_w, int *signal){
    
    long long current_d = short_sum * long_w - long_sum * short_w;
    // if (fabs(current_d) < 1e-6) current_d = 0.0;  

    int above = (current_d > 0);

    if (has_prev_d) {
        if (!prev_above && above) {
            buy_count++;
            *signal = 1; // BUY
        } 
        else if (prev_above && !above) {
            sell_count++;
            *signal = -1; // SELL
        }
        
    }
    // Save current d_t for the next trade iteration
    prev_above = above;
    has_prev_d = 1;

    // return new_signal;
}


//VWAP function: calculate VWAP for each new trade
double vwap(double new_p, double new_q, double *pq_sum, double *q_sum){
    *pq_sum += new_p*new_q;
    *q_sum += new_q;

    return *pq_sum/ *q_sum ;
}

void update_sma_running(long long price, int trade_count, long long *buf, long long *sum, int window){
    int index = trade_count % window;
    *sum -= buf[index];
    buf[index] = price;
    *sum += price;
}


void update_sma_static(long long price, int trade_count, long long *buf, long long *sum, int window){
    int index = trade_count % window;
    buf[index] = price;
    *sum = 0;
    for (int i=0; i<window; i++){
        *sum += buf[i];
    }
}

// Reset engine state - Stage C Part 2
void reset_engine_state(void)
{
    num_bars = 0;  ohlc_trades = 0;  ohlc_second = -1;
    has_prev_d = 0;  prev_above = 0;
    buy_count = 0;  sell_count = 0;
}
