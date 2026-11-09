#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "open_trades_fp.h"

int above = 0;
int prev_above = 0;
int has_prev_d = 0; // Tracks if previous d_t exists
int buy_count = 0;
int sell_count = 0;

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
