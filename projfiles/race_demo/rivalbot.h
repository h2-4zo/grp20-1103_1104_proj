#ifndef RIVALBOT_H
#define RIVALBOT_H

#include <stddef.h>
#include <stdint.h>

/*
 * Rival-bot simulation (Stage C, task 6).
 *
 * Idea: while the engine runs, only RECORD each signal together with the
 * reaction time (processing time of the triggering trade). After the run,
 * the P&L against a rival of any reaction time R is computed from those
 * records, so one run is enough for the whole R sweep.
 */

/* Allocate room for `capacity` signals. Call BEFORE the timed loop. */
void rival_init(size_t capacity);

/* Call once per trade, AFTER the reaction time has been measured.
 * Gives the previous signal (if it is still waiting) the price of the
 * trade that followed it ("next trade in the file").
 * Call this BEFORE rival_record_signal() for the same trade. */
void rival_on_trade(double price);

/* Call when a trade triggered a signal. type: +1 = BUY, -1 = SELL.
 * idx = trade index, price = price of the triggering trade,
 * react_ns = processing time of that trade (t_end - t_start, in ns). */
void rival_record_signal(int type, long long idx, double price, uint64_t react_ns);

/* P&L against a rival that reacts in R_ns nanoseconds.
 *   we win  (react_ns <  R_ns) -> trade at the triggering trade's price
 *   we lose (react_ns >= R_ns) -> trade at the next trade's price
 * Hold at most 1 BTC. P&L = sum(sell prices) - sum(buy prices).
 * won / holding may be NULL. */
double rival_pnl(double R_ns, int *won, int *holding);

/* Print a summary (signals, reaction-time stats, P&L at R = 1 us) and write
 * rival_<label>.dat with columns: R_us  pnl  signals_won  (R = 0.1..100 us). */
void rival_report(const char *label);

void rival_free(void);

#endif
