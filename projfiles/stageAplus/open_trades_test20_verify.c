#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "timing.h"
#include "led.h"
#include "open_trades.h"

// --------------------TEST20 VALUES------------------------------------------------------


// Test20 uses SMA windows of 3 and 5
#define SHORT_WINDOW 3
#define LONG_WINDOW 5

// test20 plot start and count
#define PLOT_START 1
#define PLOT_COUNT 20

#define FILE_NAME "../csv_files/test20_grp20.csv"
FILE *plot_file = NULL;


// --------------------------------------------------------------------------

#define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */

// --------------------------------------------------------------------------

// // OHLC values
// typedef struct {
//     long long second;
//     double open, high, low, close;
//     int trades;
// } OHLCBar;

// OHLCBar bars[MAX_BARS];         
// int num_bars = 0;


// // ohlc state
// long long ohlc_second = -1;
// double ohlc_open = 0.0, ohlc_high = 0.0, ohlc_low = 0.0, ohlc_close = 0.0;
// int ohlc_trades = 0;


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
    char maker[16];
    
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


//VWAP function: calculate VWAP for each new trade
double vwap(double new_p, double new_q, double *pq_sum, double *q_sum){
    *pq_sum += new_p*new_q;
    *q_sum += new_q;

    return *pq_sum/ *q_sum ;
}



// /* Store the bar that has just finished */
// void save_ohlc_bar(void)
// {
//     if (num_bars >= MAX_BARS) {
//         fprintf(stderr, "Too many OHLC bars, dropping the rest\n");
//         return;
//     }
//     bars[num_bars].second = ohlc_second;
//     bars[num_bars].open   = ohlc_open;
//     bars[num_bars].high   = ohlc_high;
//     bars[num_bars].low    = ohlc_low;
//     bars[num_bars].close  = ohlc_close;
//     bars[num_bars].trades = ohlc_trades;
//     num_bars++;
// }

// /* Print every saved bar as a table */
// void print_all_ohlc(void)
// {
//     printf("\nOne-second OHLC bars (second = time / 1,000,000)\n");
//     printf("%-12s %-15s %-15s %-15s %-15s %s\n",
//            "second", "open", "high", "low", "close", "trades");
//     for (int i = 0; i < num_bars; i++) {
//         printf("%-12lld %-15.8f %-15.8f %-15.8f %-15.8f %d\n",
//                bars[i].second, bars[i].open, bars[i].high,
//                bars[i].low, bars[i].close, bars[i].trades);
//     }
// }

// /* Update the one-second bar with a new trade */
// void update_ohlc(double price, long long time_us)
// {
//     long long sec = time_us / 1000000;      /* integer division drops the microseconds */

//     if (ohlc_trades > 0 && sec == ohlc_second) {
//         /* same second: update the running bar */
//         if (price > ohlc_high) ohlc_high = price;
//         if (price < ohlc_low)  ohlc_low  = price;
//         ohlc_close = price;
//         ohlc_trades++;
//     } else {
//         /* new second: finish the old bar, then start a new one */
//         if (ohlc_trades > 0) save_ohlc_bar();   
//         ohlc_second = sec;
//         ohlc_open = ohlc_high = ohlc_low = ohlc_close = price;
//         ohlc_trades = 1;
//     }
// }

// --------------------------------------------------------------------------

// Update SMA whenever a new trade arrives
// --------------------------------------------------------------------------

// --------------------OLD SMA FUNCTION---------------------------------------------

// void update_sma(double price, int trade_count)
// {
//     int short_index = trade_count % SHORT_WINDOW;
//     int long_index = trade_count % LONG_WINDOW;

//     short_sum -= short_prices[short_index];
//     long_sum -= long_prices[long_index];

//     short_prices[short_index] = price;
//     long_prices[long_index] = price;

//     short_sum += price;
//     long_sum += price;

//     // trade_count++;

//     if (trade_count >= SHORT_WINDOW) {
//         short_sma = short_sum / SHORT_WINDOW;
//     }

//     if (trade_count >= LONG_WINDOW) {
//         long_sma = long_sum / LONG_WINDOW;
//     }
// }

// --------------------END OF OLD SMA FUNCTION---------------------------------------------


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

// --------------------------------------------------------------------------

// Open the plotting data file
int plot_init(void)
{
    plot_file = fopen("./files/signals.dat", "w");

    if (plot_file == NULL) {
        perror("./files/signals.dat");
        return 0;
    }

    return 1;
}

// Write one trade's calculated values
void plot_write(long long trade_no,
                double price,
                double sma_short,
                double sma_long,
                int signal)
{
    if (plot_file == NULL)
        return;

    if (trade_no < PLOT_START ||
        trade_no >= PLOT_START + PLOT_COUNT)
        return;

    fprintf(plot_file, "%lld %.8f %.8f %.8f %d\n",
            trade_no, price,
            sma_short, sma_long, signal);
}

// Close the data file and create the graph
int plot_finish(void)
{
    if (plot_file == NULL)
        return 0;

    fclose(plot_file);
    plot_file = NULL;

    FILE *gp = fopen("./files/plot_signals.gp", "w");

    if (gp == NULL) {
        perror("./files/plot_signals.gp");
        return 0;
    }

    fprintf(gp, "set terminal pngcairo size 1400,800\n");
    fprintf(gp, "set output './files/signals.png'\n");
    fprintf(gp, "set title 'Group 20 SMA Crossover Signals'\n");
    fprintf(gp, "set xlabel 'Trade Number'\n");
    fprintf(gp, "set ylabel 'Price (USDT)'\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key outside\n");

    fprintf(gp,
        "plot './files/signals.dat' using 1:2 with lines "
        "title 'Price', \\\n"
        "'' using 1:3 with lines "
        "title 'SMA 35', \\\n"
        "'' using 1:4 with lines "
        "title 'SMA 200', \\\n"
        "'' using 1:($5==1?$2:1/0) "
        "with points pt 9 ps 1.5 lc rgb 'green' "
        "title 'BUY', \\\n"
        "'' using 1:($5==-1?$2:1/0) "
        "with points pt 11 ps 1.5 lc rgb 'red' "
        "title 'SELL'\n"
    );

    fclose(gp);
    if (system("gnuplot ./files/plot_signals.gp") != 0) {
        fprintf(stderr, "gnuplot failed. Check that gnuplot is installed.\n");
        return 0;
    }
    puts("Generated signals.dat and signals.png");
    return 1;


    // return system("gnuplot plot_signals.gp") == 0;
}



int main(void)
{
    
    // open_trades(FILE_NAME);     // OLD CODE

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL){perror(FILE_NAME); return 1;}

    if (!plot_init()) { fclose(fp); return 1; }

    printf("%-8s %16s %16s %-6s %16s %16s %16s %-6s\n",
        "trade", "price", "qty", "is_buy", "VWAP", "SMA_short", "SMA_long", "signal");


    long long t;
    double p;
    double q;
    int is_buy;

    // Number of trades processed
    int trade_count = 1;

    //VWAP sum of pq and sum of q
    double pq_sum = 0, q_sum = 0;

    // Running sums
    double short_sum = 0.0, long_sum = 0.0;

    // Calculated SMA values
    double short_sma = 0.0, long_sma = 0.0;

    // Circular arrays for storing recent prices
    double short_prices[SHORT_WINDOW] = {0}, long_prices[LONG_WINDOW] = {0};

    // Signal tracking variables
    double prev_d = 0.0;
    int has_prev_d = 0; // Tracks if previous d_t exists
    int buy_count = 0;
    int sell_count = 0;


    while (read_trade(fp, &t, &p, &q, &is_buy)){
        //vwap function
        double current_vwap = vwap(p,q, &pq_sum, &q_sum);

        update_ohlc(p, t);

        //SHORT SMA
        // update_sma_running(p, trade_count, short_prices, &short_sum, SHORT_WINDOW);
        update_sma_static(p, trade_count, short_prices, &short_sum, SHORT_WINDOW);
        if (trade_count >= SHORT_WINDOW) short_sma = short_sum / SHORT_WINDOW;

        //LONG SMA
        // update_sma_running(p, trade_count, long_prices, &long_sum, LONG_WINDOW);
        update_sma_static(p, trade_count, long_prices, &long_sum, LONG_WINDOW);
        if (trade_count >= LONG_WINDOW)  long_sma  = long_sum  / LONG_WINDOW;


        int signal = 0; // 0 = NONE, 1 = BUY, -1 = SELL

        // Crossover logic starts once LONG_WINDOW is full
        if (trade_count >= LONG_WINDOW) {
            double current_d = short_sma - long_sma;

            if (has_prev_d) {
                if (prev_d <= 0.0 && current_d > 0.0) {
                    signal = 1; // BUY
                    buy_count++;
                } 
                else if (prev_d >= 0.0 && current_d < 0.0) {
                    signal = -1; // SELL
                    sell_count++;
                }
            }

            // Save current d_t for the next trade iteration
            prev_d = current_d;
            has_prev_d = 1;
        }

        // GNUPlot write to signals.dat
        if (trade_count >= LONG_WINDOW) {
            plot_write(trade_count, p, short_sma, long_sma, signal);
        }

        printf("%-8d %16.8f %16.8f %-6d %16.8f %16.8f %16.8f %-6s\n",
            trade_count, 
            p, 
            q, 
            is_buy, 
            current_vwap, 
            short_sma, 
            long_sma,
            signal == 1 ? "BUY" : signal == -1 ? "SELL" : "");
        trade_count++;
    }

    fclose(fp);

    if (ohlc_trades > 0) save_ohlc_bar();

    //Signal Sumary
    printf("\n--- Signal Summary ---\n");
    printf("Total BUY Signals: %d\n", buy_count);
    printf("Total SELL Signals: %d\n", sell_count);

    print_all_ohlc();

    // plot into signals.png
    return plot_finish() ? 0 : 1;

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