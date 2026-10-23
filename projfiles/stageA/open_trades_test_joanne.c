#include <stdio.h>
#include <stdint.h>
#include "../timing.h"
#include "../led.h"
#include "../trade_io.c"

// Test20 uses SMA windows of 3 and 5
// Group 20 actual windows are 35 and 200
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

// Update SMA whenever a new trade arrives
void update_sma(double price)
{
    // Find positions in circular arrays
    int short_index = trade_count % SHORT_WINDOW;
    int long_index = trade_count % LONG_WINDOW;

    // Subtract oldest prices
    short_sum -= short_prices[short_index];
    long_sum -= long_prices[long_index];

    // Replace oldest prices with new price
    short_prices[short_index] = price;
    long_prices[long_index] = price;

    // Add new price to running sums
    short_sum += price;
    long_sum += price;

    // Increase trade count
    trade_count++;

    // Calculate short SMA once 3 trades are available
    if (trade_count >= SHORT_WINDOW) {
        short_sma = short_sum / SHORT_WINDOW;
    }

    // Calculate long SMA once 5 trades are available
    if (trade_count >= LONG_WINDOW) {
        long_sma = long_sum / LONG_WINDOW;
    }
}

int main(void)
{
    // Open the test CSV
    open_trades("../csv_files/test20_grp20.csv");

    // Read trades one at a time
    while (next_trade()) {

        double p = trade_price();
        double q = trade_qty();

        // Update SMA using current trade price
        update_sma(p);

        // Print trade information
        printf("\nTrade %d\n", trade_count);
        printf("Price: %.8f\n", p);
        printf("Quantity: %.8f\n", q);

        // Print short SMA
        if (trade_count >= SHORT_WINDOW) {
            printf("SMA_%d: %.8f\n",
                   SHORT_WINDOW, short_sma);
        } else {
            printf("SMA_%d: N/A\n", SHORT_WINDOW);
        }

        // Print long SMA
        if (trade_count >= LONG_WINDOW) {
            printf("SMA_%d: %.8f\n",
                   LONG_WINDOW, long_sma);
        } else {
            printf("SMA_%d: N/A\n", LONG_WINDOW);
        }
    }

    // Close the CSV file
    close_trades();

    return 0;
}

