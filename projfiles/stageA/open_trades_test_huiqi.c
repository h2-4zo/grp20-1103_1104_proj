#include <stdio.h>
#include <stdint.h>
#include "../timing.h"
#include "../led.h"
#include "../trade_io.c"

// Test20 uses SMA windows of 3 and 5
#define SHORT_WINDOW 3
#define LONG_WINDOW 5

// Circular arrays for storing recent prices
double short_prices[SHORT_WINDOW] = {0};
double long_prices[LONG_WINDOW] = {0};

// Running sums
double short_sum = 0.0;
double long_sum = 0.0;

// Calculated SMA values
double short_sma = 0.0;
double long_sma = 0.0;

// Number of trades processed
int trade_count = 0;

// Signal tracking variables
double prev_d = 0.0;
int has_prev_d = 0; // Tracks if previous d_t exists
int buy_count = 0;
int sell_count = 0;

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

int main(void)
{
    open_trades("../csv_files/test20_grp20.csv");

    while (next_trade()) {
        double p = trade_price();
        double q = trade_qty();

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

        // Print trade output
        printf("\nTrade %d | Price: %.8f | Qty: %.8f\n", trade_count, p, q);

        if (trade_count >= SHORT_WINDOW) {
            printf("SMA_%d: %.8f\n", SHORT_WINDOW, short_sma);
        } else {
            printf("SMA_%d: N/A\n", SHORT_WINDOW);
        }

        if (trade_count >= LONG_WINDOW) {
            printf("SMA_%d: %.8f\n", LONG_WINDOW, long_sma);
        } else {
            printf("SMA_%d: N/A\n", LONG_WINDOW);
        }

        // Print Signal
        if (signal == 1) {
            printf("SIGNAL: BUY\n");
        } else if (signal == -1) {
            printf("SIGNAL: SELL\n");
        } else {
            printf("SIGNAL: NONE\n");
        }
    }

    close_trades();

    printf("\n--- Signal Summary ---\n");
    printf("Total BUY Signals: %d\n", buy_count);
    printf("Total SELL Signals: %d\n", sell_count);

    return 0;
}