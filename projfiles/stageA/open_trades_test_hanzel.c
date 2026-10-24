#include <stdio.h>
#include <stdint.h>
#include "../timing.h"
#include "../led.h"
#include "../trade_io.c"

#define SHORT_N 3
#define LONG_N 5

//for the now_ns() function
double pq_sum = 0, q_sum = 0, short_sma_sum = 0, long_sma_sum = 0;
double short_sma_arr[SHORT_N];
double long_sma_arr[LONG_N];

double vwap(double new_p, double new_q);
double sma_running(double new_p, int trade_num);

void printArray(double arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%f  ", arr[i]);
    }
    printf("\n");
}

double vwap(double new_p, double new_q){
    pq_sum += new_p*new_q;
    q_sum += new_q;

    return pq_sum/q_sum;
}

// double sma_running(double new_p, int trade_num){
    
//     //short running SMA
//     if(trade_num >= SHORT_N){
//         if (trade_num == SHORT_N){

//             short_sma_sum += new_p;
//             short_sma_arr[trade_num-1] = new_p;

//         } else{

//             short_sma_sum = short_sma_sum + new_p - short_sma_arr[0];
//             for(int i=0; i < SHORT_N - 1; i++){
//                 short_sma_arr[i] = short_sma_arr[i+1];
//             }
//             short_sma_arr[SHORT_N-1] = new_p;

//         }
        
//         printArray(short_sma_arr, sizeof(short_sma_arr)/sizeof(short_sma_arr[0]));
//         double short_sma = short_sma_sum / SHORT_N;
//         printf("\nShort SMA:  %f", short_sma);
//         printf("\n\n");


//     } else {
//         short_sma_sum += new_p;
//         short_sma_arr[trade_num-1] = new_p;
//         printArray(short_sma_arr, sizeof(short_sma_arr)/sizeof(short_sma_arr[0]));
//     }

//     // short_sma_sum += new_p;
//     // short_sma_arr[trade_num-1] = new_p;
//     // printArray(short_sma_arr, sizeof(short_sma_arr)/sizeof(short_sma_arr[0]));

//     //long running SMA
//     if(trade_num >= LONG_N){
//         if (trade_num == LONG_N){

//             long_sma_sum += new_p;
//             long_sma_arr[trade_num-1] = new_p;

//         } else{

//             long_sma_sum = long_sma_sum + new_p - long_sma_arr[0];
//             for(int i=0; i < LONG_N - 1; i++){
//                 long_sma_arr[i] = long_sma_arr[i+1];
//             }
//             long_sma_arr[LONG_N-1] = new_p;

//         }
        
//         printArray(long_sma_arr, sizeof(long_sma_arr)/sizeof(long_sma_arr[0]));
//         double long_sma = long_sma_sum / LONG_N;
//         printf("\nLong SMA:  %f", long_sma);
//         printf("\n\n");

//     } else {
//         long_sma_sum += new_p;
//         long_sma_arr[trade_num-1] = new_p;
//         printArray(long_sma_arr, sizeof(long_sma_arr)/sizeof(long_sma_arr[0]));
//     }

//     return 0;
// }


int main(void){

    open_trades("../csv_files/test20_grp20.csv");
    int t=1;
    while (next_trade()) {
        double p = trade_price();
        double q = trade_qty();
        /* update VWAP sums, OHLC bar, SMA windows, signal */

        printf("\nTrade %d price: %f\n", t, p);   printf("Trade %d Quantity: %f\n", t, q);
        double current_vwap = vwap(p,q);
        printf("\nVWAP value at Trade %d:\t%f\n", t, current_vwap);
        // sma_running(p, t);

        printf("--------------------------------------------------------------\n");


        t++;
    }
    close_trades();

    return 0;
}