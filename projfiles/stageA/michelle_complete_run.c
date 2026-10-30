#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "trade_io.h"

#define SHORT_WINDOW 3
#define LONG_WINDOW 5
#define EPS 1e-7
#define PLOT_START 1
#define PLOT_COUNT 20

static double total_pq = 0, total_qty = 0;
static long long current_second = -1, bar_trades = 0, bar_count = 0;
static double open_p, high_p, low_p, close_p;
static double short_prices[SHORT_WINDOW] = {0};
static double long_prices[LONG_WINDOW] = {0};
static double short_sum = 0, long_sum = 0;
static double sma_short = 0, sma_long = 0;
static double previous_diff = 0;
static int have_previous = 0, buys = 0, sells = 0;
static FILE *plot_file = NULL;

void calculate_vwap(double price, double qty) {
    total_pq += price * qty;
    total_qty += qty;
}

void print_ohlc(void) {
    if (current_second == -1) return;
    printf("OHLC %lld: O=%.8f H=%.8f L=%.8f C=%.8f trades=%lld\n",
           current_second, open_p, high_p, low_p, close_p, bar_trades);
    bar_count++;
}

void calculate_ohlc(double price, long long timestamp) {
    long long second = timestamp / 1000000LL;
    if (current_second != second) {
        if (current_second != -1) print_ohlc();
        current_second = second;
        open_p = high_p = low_p = close_p = price;
        bar_trades = 1;
    } else {
        if (price > high_p) high_p = price;
        if (price < low_p) low_p = price;
        close_p = price;
        bar_trades++;
    }
}

void calculate_sma(double price, long long count) {
    int si = (int)((count - 1) % SHORT_WINDOW);
    int li = (int)((count - 1) % LONG_WINDOW);
    if (count > SHORT_WINDOW) short_sum -= short_prices[si];
    if (count > LONG_WINDOW) long_sum -= long_prices[li];
    short_prices[si] = price;
    long_prices[li] = price;
    short_sum += price;
    long_sum += price;
    if (count >= SHORT_WINDOW) sma_short = short_sum / SHORT_WINDOW;
    if (count >= LONG_WINDOW) sma_long = long_sum / LONG_WINDOW;
}

int check_signal(long long count) {
    if (count < LONG_WINDOW) return 0;
    double diff = sma_short - sma_long;
    if (fabs(diff) < EPS) diff = 0.0;
    int signal = 0;
    if (have_previous) {
        if (previous_diff <= 0 && diff > 0) { signal = 1; buys++; }
        else if (previous_diff >= 0 && diff < 0) { signal = -1; sells++; }
    }
    previous_diff = diff;
    have_previous = 1;
    return signal;
}

int plot_init(void) {
    plot_file = fopen("signals.dat", "w");
    if (!plot_file) perror("signals.dat");
    return plot_file != NULL;
}

void plot_write(long long count, double price, double short_sma,
                double long_sma, int signal) {
    if (!plot_file || count < PLOT_START || count >= PLOT_START + PLOT_COUNT)
        return;
    fprintf(plot_file, "%lld %.8f %.8f %.8f %d\n",
            count, price, short_sma, long_sma, signal);
}

int plot_finish(void) {
    if (!plot_file) return 0;
    fclose(plot_file);
    plot_file = NULL;
    FILE *gp = fopen("plot_signals.gp", "w");
    if (!gp) { perror("plot_signals.gp"); return 0; }
    fprintf(gp, "set terminal pngcairo size 1400,800\n");
    fprintf(gp, "set output 'signals.png'\n");
    fprintf(gp, "set title 'Group 20: Test20 SMA Crossovers'\n");
    fprintf(gp, "set xlabel 'Trade Number'\n");
    fprintf(gp, "set ylabel 'Price (USDT)'\n");
    fprintf(gp, "set grid\nset key outside\n");
    fprintf(gp, "set format y '%%.2f'\n");
    fprintf(gp, "plot 'signals.dat' using 1:2 with lines title 'Price', \\\n");
    fprintf(gp, "     '' using 1:3 with lines title 'SMA 3', \\\n");
    fprintf(gp, "     '' using 1:4 with lines title 'SMA 5', \\\n");
    fprintf(gp, "     '' using 1:($5==1?$2:1/0) with points pt 9 ps 2 lc rgb 'green' title 'BUY', \\\n");
    fprintf(gp, "     '' using 1:($5==-1?$2:1/0) with points pt 11 ps 2 lc rgb 'red' title 'SELL'\n");
    fclose(gp);
    if (system("gnuplot plot_signals.gp") != 0) {
        fprintf(stderr, "gnuplot failed. Check that gnuplot is installed.\n");
        return 0;
    }
    puts("Generated signals.dat and signals.png");
    return 1;
}

int main(int argc, char **argv) {
    const char *filename = argc > 1 ? argv[1] : "test20.csv";
    if (!open_trades(filename)) return 1;
    if (!plot_init()) { close_trades(); return 1; }
    while (next_trade()) {
        long long count = trade_number();
        double price = trade_price();
        double qty = trade_qty();
        long long timestamp = trade_time();
        calculate_vwap(price, qty);
        calculate_ohlc(price, timestamp);
        calculate_sma(price, count);
        int signal = check_signal(count);
        if (count >= LONG_WINDOW) {
            plot_write(count, price, sma_short, sma_long, signal);
            if (signal != 0)
                printf("%s at trade %lld\n", signal == 1 ? "BUY" : "SELL", count);
        }
    }
    if (current_second != -1) print_ohlc();
    printf("Trades: %lld\nFinal VWAP: %.8f\nOHLC bars: %lld\nBUY: %d SELL: %d\n",
           trade_number(), total_qty > 0 ? total_pq / total_qty : 0.0,
           bar_count, buys, sells);
    close_trades();
    return plot_finish() ? 0 : 1;
}