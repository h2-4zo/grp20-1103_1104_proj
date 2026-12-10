#ifndef OPENTRADES_H
#define OPENTRADES_H


#define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */
#define MAX_TRADES 12000000UL
#define PRICE_SCALE 100LL



#ifndef PLOT_START
#define PLOT_START 29815
#endif
#ifndef PLOT_COUNT
#define PLOT_COUNT 2000
#endif
// OHLC values
typedef struct {
    long long second;
    double open, high, low, close;
    int trades;
} OHLCBar;

typedef struct {
    long long ts;
    long long price;
    double qty;
    int is_buy;
    int signal;
} Trade;

// OHLC Functions
void save_ohlc_bar(void);
void write_all_ohlc(void);
void update_ohlc(double price, long long time_us);
void print_all_ohlc(void);

//GNUPlot Functions
int plot_init(void);
void plot_write(long long trade_no,double price,double sma_short,double sma_long,int signal);
int plot_finish(void);


//VWAP Function
double vwap(double new_p, double new_q, double *pq_sum, double *q_sum);

// SMA Functions
void update_sma_running(long long price, int trade_count, long long *buf, long long *sum, int window);
void update_sma_static(long long price, int trade_count, long long *buf, long long *sum, int window);

// signal functions
void signal_check(long long short_sum, long long long_sum, int short_w, int long_w, int *signal);
// Global Value
extern OHLCBar bars[MAX_BARS]; 
// static Trade trades[MAX_TRADES];
extern Trade *trades_global;
extern int num_bars;
extern int ohlc_trades;

extern int prev_above;
extern int above;
extern int has_prev_d; // Tracks if previous d_t exists
extern int buy_count;
extern int sell_count;

// Reset engine state - Stage C Part 2
void reset_engine_state(void);

#endif