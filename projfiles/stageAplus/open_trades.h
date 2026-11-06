#ifndef OPENTRADES_H
#define OPENTRADES_H


#define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */

// OHLC values
typedef struct {
    long long second;
    double open, high, low, close;
    int trades;
} OHLCBar;

// Functions
void save_ohlc_bar(void);
void write_all_ohlc(void);
void update_ohlc(double price, long long time_us);
void print_all_ohlc(void);


// Global Value
extern OHLCBar bars[MAX_BARS];         
extern int num_bars;
extern int ohlc_trades;

#endif