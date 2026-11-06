#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "open_trades.h"

double prev_d = 0.0;
int has_prev_d = 0; // Tracks if previous d_t exists
int buy_count = 0;
int sell_count = 0;

void signal_check(double short_sma, double long_sma){
    double current_d = short_sma - long_sma;
    // int new_signal = 0;

    if (has_prev_d) {
        if (prev_d <= 0.0 && current_d > 0.0) {
            buy_count++;
            // new_signal = 1; // BUY
        } 
        else if (prev_d >= 0.0 && current_d < 0.0) {
            sell_count++;
            // new_signal = -1; // SELL
        }
        
    }
    // Save current d_t for the next trade iteration
    prev_d = current_d;
    has_prev_d = 1;

    // return new_signal;
}
