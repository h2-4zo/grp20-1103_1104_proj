#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../timing.h"
#include "../led.h"
#include "../trade_io.c"

#define MAX_LINE 512
#define MAX_TRADES 1000

// Structure to store a single trade
typedef struct {
    int t;                  // Trade number (1, 2, 3...)
    long long trade_id;     // Field 1
    double price;           // Field 2 (p_t)
    double qty;             // Field 3 (q_t)
    double quote_qty;       // Field 4
    long long timestamp;    // Field 5 (tau_t) in microseconds
    bool is_buyer_maker;    // Field 6
    bool is_best_match;     // Field 7
} Trade;

// Structure to store 1-second OHLC bar data
typedef struct {
    long long second;
    double open;
    double high;
    double low;
    double close;
    int trades;
} OHLCBar;

int main() {
    int short_win = 3;
    int long_win = 5;

    // Open CSV file
    FILE *file = fopen("../csv_files/test20_grp20.csv", "r");
    if (!file) {
        printf("Error: Could not open file test20_grp20.csv\n");
        return 1;
    }

    Trade trades[MAX_TRADES];
    int count = 0;
    char line[MAX_LINE];

    // Read CSV line by line
    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) < 5) continue; // Skip empty lines

        char is_buyer_str[10], is_best_str[10];
        Trade *tr = &trades[count];
        tr->t = count + 1;

        // Parse fields
        int parsed = sscanf(line, "%lld,%lf,%lf,%lf,%lld,%9[^,],%9s",
                            &tr->trade_id, &tr->price, &tr->qty, &tr->quote_qty,
                            &tr->timestamp, is_buyer_str, is_best_str);

        if (parsed >= 6) {
            tr->is_buyer_maker = (strstr(is_buyer_str, "True") != NULL);
            tr->is_best_match = (strstr(is_best_str, "True") != NULL);
            count++;
        }
    }
    fclose(file);

    // Header outputs
    printf("%-7s %-15s %-12s %-6s %-15s %-15s %-15s %-7s\n", 
           "trade", "price", "qty", "is_buy", "VWAP", "SMA_3", "SMA_5", "signal");

    double cum_pv = 0.0;
    double cum_v = 0.0;

    int buy_signals = 0;
    int sell_signals = 0;

    double prev_short_sma = -1.0;
    double prev_long_sma = -1.0;
    bool has_prev_short = false;
    bool has_prev_long = false;

    // Array to store OHLC bars dynamically by second
    OHLCBar bars[MAX_TRADES];
    int num_bars = 0;

    for (int i = 0; i < count; i++) {
        Trade tr = trades[i];
        int is_buy = tr.is_buyer_maker ? 0 : 1;

        // VWAP Calculation
        cum_pv += tr.price * tr.qty;
        cum_v += tr.qty;
        double vwap = cum_pv / cum_v;

        // Short SMA Calculation
        double short_sma = 0.0;
        bool has_short = false;
        if (i + 1 >= short_win) {
            double sum = 0.0;
            for (int k = i - short_win + 1; k <= i; k++) {
                sum += trades[k].price;
            }
            short_sma = sum / short_win;
            has_short = true;
        }

        // Long SMA Calculation
        double long_sma = 0.0;
        bool has_long = false;
        if (i + 1 >= long_win) {
            double sum = 0.0;
            for (int k = i - long_win + 1; k <= i; k++) {
                sum += trades[k].price;
            }
            long_sma = sum / long_win;
            has_long = true;
        }

        // Crossover Signal Logic
        char signal_str[10] = "";
        if (has_short && has_long && has_prev_short && has_prev_long) {
            if (prev_short_sma <= prev_long_sma && short_sma > long_sma) {
                strcpy(signal_str, "BUY");
                buy_signals++;
            } else if (prev_short_sma >= prev_long_sma && short_sma < long_sma) {
                strcpy(signal_str, "SELL");
                sell_signals++;
            }
        }

        // Print Trade Line
        char short_str[20], long_str[20];
        if (has_short) sprintf(short_str, "%.8f", short_sma);
        else sprintf(short_str, "-");

        if (has_long) sprintf(long_str, "%.8f", long_sma);
        else sprintf(long_str, "-");

        printf("%-7d %-15.8f %-12.8f %-6d %-15.8f %-15s %-15s %-7s\n",
               tr.t, tr.price, tr.qty, is_buy, vwap, short_str, long_str, signal_str);

        // Update previous SMAs for next iteration
        if (has_short) {
            prev_short_sma = short_sma;
            has_prev_short = true;
        }
        if (has_long) {
            prev_long_sma = long_sma;
            has_prev_long = true;
        }

        // 1-Second OHLC Processing (second = timestamp / 1,000,000)
        long long sec = tr.timestamp / 1000000;
        if (num_bars > 0 && bars[num_bars - 1].second == sec) {
            // Update existing bar
            if (tr.price > bars[num_bars - 1].high) bars[num_bars - 1].high = tr.price;
            if (tr.price < bars[num_bars - 1].low) bars[num_bars - 1].low = tr.price;
            bars[num_bars - 1].close = tr.price;
            bars[num_bars - 1].trades++;
        } else {
            // Create new bar
            bars[num_bars].second = sec;
            bars[num_bars].open = tr.price;
            bars[num_bars].high = tr.price;
            bars[num_bars].low = tr.price;
            bars[num_bars].close = tr.price;
            bars[num_bars].trades = 1;
            num_bars++;
        }
    }

    // Summary output
    printf("\nFinal VWAP: %.8f\n", cum_pv / cum_v);
    printf("Signals: %d BUY, %d SELL\n\n", buy_signals, sell_signals);

    // Print OHLC table
    printf("One-second OHLC bars (second = time / 1,000,000)\n");
    printf("%-12s %-15s %-15s %-15s %-15s %-7s\n", "second", "open", "high", "low", "close", "trades");
    for (int i = 0; i < num_bars; i++) {
        printf("%-12lld %-15.8f %-15.8f %-15.8f %-15.8f %-7d\n",
               bars[i].second, bars[i].open, bars[i].high, bars[i].low, bars[i].close, bars[i].trades);
    }

    return 0;
}