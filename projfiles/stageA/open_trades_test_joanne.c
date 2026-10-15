#include <stdio.h>
#include <stdint.h>
#include "../timing.h"
#include "../led.h"
#include "../trade_io.c"
//for the now_ns() function

int main(void){

    open_trades("../csv_files/test20_grp20.csv");
    int t=1;
    while (next_trade()) {
        double p = trade_price();
        double q = trade_qty();
        /* update VWAP sums, OHLC bar, SMA windows, signal */
        printf("\nTrade %d price: %f\n", t, p);   printf("Trade %d Quantity: %f\n", t, q);
        t++;
    }
    close_trades();

    return 0;
}