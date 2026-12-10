#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "open_trades.h"

//VWAP function: calculate VWAP for each new trade
double vwap(double new_p, double new_q, double *pq_sum, double *q_sum){
    *pq_sum += new_p*new_q;
    *q_sum += new_q;

    return *pq_sum/ *q_sum ;
}

void update_sma_running(double price, int trade_count, double *buf, double *sum, int window){
    int index = trade_count % window;
    *sum -= buf[index];
    buf[index] = price;
    *sum += price;
}


void update_sma_static(double price, int trade_count, double *buf, double *sum, int window){
    int index = trade_count % window;
    buf[index] = price;
    *sum = 0;
    for (int i=0; i<window; i++){
        *sum += buf[i];
    }
}
