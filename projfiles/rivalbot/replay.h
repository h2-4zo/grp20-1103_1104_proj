#ifndef REPLAY_H
#define REPLAY_H

#include <stddef.h>
#include "open_trades_fp.h"   /* Trade, PRICE_SCALE, engine functions */

/*
 * Replay trades in timestamp order at a chosen speed.
 *   trades      : array of trades already loaded in memory
 *   n           : number of trades in the array
 *   speed       : 1.0 = real time, 100.0 = 100x, 1000.0 = 1000x
 *   max_sim_us  : stop after this much *market* time (microseconds);
 *                 0 = replay the whole array
 *   label       : text printed in the report
 *   verbose     : 1 = print every signal (only sensible at low speed)
 */

void replay_run(Trade *trades, size_t n, int short_w, int long_w,
                double speed, long long max_sim_us,
                const char *label, int verbose,
                int slow, int use_led);

#endif
