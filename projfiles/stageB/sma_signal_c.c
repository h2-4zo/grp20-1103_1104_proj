/* sma_signal_c.c : the C reference versions of update_sma_running() and
 * signal_check() from open_trades.c, compiled in their own file so the compiler
 * cannot inline them into the benchmark loop.
 *
 * Only change from open_trades.c: signal_check keeps its state in a SigState
 * struct instead of globals, so it can be tested independently.
 */
#include <math.h>
#include "sma_signal.h"

/* Exact copy of update_sma_running() from open_trades.c */
__attribute__((noinline))
void update_sma_running_c(double price, int trade_count, double *buf, double *sum, int window)
{
    int index = trade_count % window;
    *sum -= buf[index];
    buf[index] = price;
    *sum += price;
}

/* Same function with restrict: a promise that buf and sum do not overlap, so
 * the compiler does not have to reload *sum after the store to buf[index]. */
__attribute__((noinline))
void update_sma_running_c_restrict(double price, int trade_count,
                                   double *restrict buf, double *restrict sum, int window)
{
    int index = trade_count % window;
    *sum -= buf[index];
    buf[index] = price;
    *sum += price;
}

/* Same logic as signal_check() in open_trades.c */
__attribute__((noinline))
void signal_check_c(double short_sma, double long_sma, int *signal, SigState *st)
{
    double d = short_sma - long_sma;
    if (fabs(d) < 1e-6) d = 0.0;          /* noise is an exact tie */

    if (st->has_prev_d) {
        if      (st->prev_d <= 0.0 && d > 0.0) { st->buy_count++;  *signal =  1; }
        else if (st->prev_d >= 0.0 && d < 0.0) { st->sell_count++; *signal = -1; }
    }
    st->prev_d = d;
    st->has_prev_d = 1;
}
