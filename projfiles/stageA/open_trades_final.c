#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../timing.h"
#include "../led.h"
#include "../trade_io.c"

// Test20 uses SMA windows of 3 and 5
#define SHORT_WINDOW 3
#define LONG_WINDOW 5

// //dev_1M uses SMA windows of 35 and 200
// #define SHORT_WINDOW 35
// #define LONG_WINDOW 200

// test20 plot start and count
#define PLOT_START 1
#define PLOT_COUNT 20

// // dev_1M plot start and count
// #define PLOT_START 1
// #define PLOT_COUNT 2000

#define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */

// #define FILE_NAME "../csv_files/test20_grp20.csv"
#define FILE_NAME "../csv_files/test20_grp20.csv"

typedef struct {
    long long second;
    double open, high, low, close;
    int trades;
} OHLCBar;

OHLCBar bars[MAX_BARS];         /* global, so it sits outside the stack */
int num_bars = 0;

FILE *plot_file = NULL;

// Circular arrays for storing recent prices
double short_prices[SHORT_WINDOW] = {0};
double long_prices[LONG_WINDOW] = {0};

// Running sums
double short_sum = 0.0, long_sum = 0.0;

// Calculated SMA values
double short_sma = 0.0, long_sma = 0.0;

// Number of trades processed
int trade_count = 0;

// Signal tracking variables
double prev_d = 0.0;
int has_prev_d = 0; // Tracks if previous d_t exists
int buy_count = 0;
int sell_count = 0;

// ohlc state
long long ohlc_second = -1;
double ohlc_open = 0.0, ohlc_high = 0.0, ohlc_low = 0.0, ohlc_close = 0.0;
int ohlc_trades = 0;

//VWAP sum of pq and sum of q
double pq_sum = 0, q_sum = 0;

//VWAP function: calculate VWAP for each new trade
double vwap(double new_p, double new_q){
    pq_sum += new_p*new_q;
    q_sum += new_q;

    return pq_sum/q_sum;
}

// /* Print the bar that is currently being built */
// void print_ohlc_bar(void)
// {
//     printf("\nOHLC  second %lld | O %.8f  H %.8f  L %.8f  C %.8f | %d trades\n",
//            ohlc_second, ohlc_open, ohlc_high, ohlc_low, ohlc_close, ohlc_trades);
// }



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

// Update SMA whenever a new trade arrives
void update_sma(double price)
{
    int short_index = trade_count % SHORT_WINDOW;
    int long_index = trade_count % LONG_WINDOW;

    short_sum -= short_prices[short_index];
    long_sum -= long_prices[long_index];

    short_prices[short_index] = price;
    long_prices[long_index] = price;

    short_sum += price;
    long_sum += price;

    trade_count++;

    if (trade_count >= SHORT_WINDOW) {
        short_sma = short_sum / SHORT_WINDOW;
    }

    if (trade_count >= LONG_WINDOW) {
        long_sma = long_sum / LONG_WINDOW;
    }
}

// Open the plotting data file
int plot_init(void)
{
    plot_file = fopen("signals.dat", "w");

    if (plot_file == NULL) {
        perror("signals.dat");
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

    FILE *gp = fopen("plot_signals.gp", "w");

    if (gp == NULL) {
        perror("plot_signals.gp");
        return 0;
    }

    fprintf(gp, "set terminal pngcairo size 1400,800\n");
    fprintf(gp, "set output 'signals.png'\n");
    fprintf(gp, "set title 'Group 20 SMA Crossover Signals'\n");
    fprintf(gp, "set xlabel 'Trade Number'\n");
    fprintf(gp, "set ylabel 'Price (USDT)'\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key outside\n");

    fprintf(gp,
        "plot 'signals.dat' using 1:2 with lines "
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
    if (system("gnuplot plot_signals.gp") != 0) {
        fprintf(stderr, "gnuplot failed. Check that gnuplot is installed.\n");
        return 0;
    }
    puts("Generated signals.dat and signals.png");
    return 1;


    // return system("gnuplot plot_signals.gp") == 0;
}



int main(void)
{
    
    open_trades(FILE_NAME);
    if (!plot_init()) { close_trades(); return 1; }
    printf("%-8s %16s %16s %16s %16s %16s %-6s\n",
       "trade", "price", "qty", "VWAP", "SMA_short", "SMA_long", "signal");
    while (next_trade()) {
        double p = trade_price();
        double q = trade_qty();

        //vwap function
        double current_vwap = vwap(p,q);

        long long t = trade_time();
        update_ohlc(p, t);

        //sma function
        update_sma(p);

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

        // // Print trade output
        // printf("\nTrade %d | Price: %.8f | Qty: %.8f\n", trade_count, p, q);
        // // Print VWAP
        // printf("\nVWAP value at Trade %d:\t%f\n", trade_count, current_vwap);

        // // Print SMA
        // if (trade_count >= SHORT_WINDOW) {
        //     printf("SMA_%d: %.8f\n", SHORT_WINDOW, short_sma);
        // } else {
        //     printf("SMA_%d: N/A\n", SHORT_WINDOW);
            
        // }

        // if (trade_count >= LONG_WINDOW) {
        //     printf("SMA_%d: %.8f\n", LONG_WINDOW, long_sma);
        // } else {
        //     printf("SMA_%d: N/A\n", LONG_WINDOW);
        // }

        // // Print Signal
        // if (signal == 1) {
        //     printf("SIGNAL: BUY\n");
        // } else if (signal == -1) {
        //     printf("SIGNAL: SELL\n");
        // } else {
        //     printf("SIGNAL: NONE\n");
        // }

        // GNUPlot write to signals.dat
        if (count >= LONG_WINDOW) {
            plot_write(trade_count, p, short_sma, long_sma, signal);
            // if (signal != 0)
            //     printf("%s at trade %lld\n", signal == 1 ? "BUY" : "SELL", count);
        }

        // printf("trade\tprice\t\tqty\t\tVWAP\t\tSMA_3\t\tSMA_5\t\tsignal\n");
        printf("%-8d %16.8f %16.8f %16.8f %16.8f %16.8f %-6s\n",
            trade_count, 
            p, 
            q, 
            current_vwap, 
            short_sma, 
            long_sma, 
            signal == 1 ? "BUY" : signal == -1 ? "SELL" : " ");

    }

    close_trades();

    if (ohlc_trades > 0) save_ohlc_bar();

    //Signal Sumary
    printf("\n--- Signal Summary ---\n");
    printf("Total BUY Signals: %d\n", buy_count);
    printf("Total SELL Signals: %d\n", sell_count);

    print_all_ohlc();

    //plot into signals.png
    return plot_finish() ? 0 : 1;

    return 0;
}