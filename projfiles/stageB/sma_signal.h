#ifndef SMA_SIGNAL_H
#define SMA_SIGNAL_H

/* State for the crossover check. In open_trades.c these are the globals
 * prev_d, has_prev_d, buy_count and sell_count; here they live in a struct so
 * the C and assembly versions can be tested side by side.
 * The layout is used by sma_signal_asm.S (offsets 0, 8, 12, 16). */
typedef struct {
    double prev_d;      /* offset 0  */
    int    has_prev_d;  /* offset 8  */
    int    buy_count;   /* offset 12 */
    int    sell_count;  /* offset 16 */
} SigState;

/* C versions (sma_signal_c.c) */
void update_sma_running_c(double price, int trade_count, double *buf, double *sum, int window);
void update_sma_running_c_restrict(double price, int trade_count,
                                   double *restrict buf, double *restrict sum, int window);
void signal_check_c(double short_sma, double long_sma, int *signal, SigState *st);

/* assembly versions (sma_signal_asm.S) */
void update_sma_running_asm(double price, int trade_count, double *buf, double *sum, int window);
void signal_check_asm(double short_sma, double long_sma, int *signal, SigState *st);

#endif
