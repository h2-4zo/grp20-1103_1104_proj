/* Checks rival_pnl() against hand-calculated answers.
 * Build: gcc -O2 -o rival_selftest rival_selftest.c rival.c && ./rival_selftest */
#include <stdio.h>
#include <math.h>
#include "rivalbot.h"

static int failures = 0;

static void check(const char *name, double got, double expected)
{
    int ok = fabs(got - expected) < 1e-6;
    printf("%-52s got %9.2f  expected %9.2f  %s\n", name, got, expected, ok ? "OK" : "FAIL");
    if (!ok) failures++;
}

/* the brief's example: buy 65000, sell 65040, buy 64990, sell 65010 (+60),
 * each signal followed by a "next trade" at a slightly different price */
static void load_brief_example(uint64_t react_ns)
{
    rival_init(16);
    rival_on_trade(0);  rival_record_signal(+1, 10, 65000.0, react_ns);
    rival_on_trade(65001.0);
    rival_record_signal(-1, 20, 65040.0, react_ns);
    rival_on_trade(65039.0);
    rival_record_signal(+1, 30, 64990.0, react_ns);
    rival_on_trade(64992.0);
    rival_record_signal(-1, 40, 65010.0, react_ns);
    rival_on_trade(65008.0);
}

int main(void)
{
    /* we are fast (0 ns) and the rival needs 1000 ns: we win every signal */
    load_brief_example(0);
    check("fast: brief example, P&L = +60", rival_pnl(1000.0, NULL, NULL), 60.0);
    rival_free();

    /* we need 5000 ns, the rival 1000 ns: we get every NEXT price.
     * (65039 + 65008) - (65001 + 64992) = +54 */
    load_brief_example(5000);
    check("slow: next-trade prices, P&L = +54", rival_pnl(1000.0, NULL, NULL), 54.0);
    check("slow vs slower rival (R=10000): we win again, +60", rival_pnl(10000.0, NULL, NULL), 60.0);
    rival_free();

    /* BUY, BUY, SELL: the second BUY is ignored (already holding) */
    rival_init(16);
    rival_on_trade(0);  rival_record_signal(+1, 1, 100.0, 0);
    rival_on_trade(100.5);  rival_record_signal(+1, 2, 101.0, 0);
    rival_on_trade(101.5);  rival_record_signal(-1, 3, 103.0, 0);
    rival_on_trade(103.5);
    check("BUY,BUY,SELL: second BUY ignored, 103-100 = +3", rival_pnl(1000.0, NULL, NULL), 3.0);
    rival_free();

    /* SELL while flat is ignored; a final BUY leaves us holding */
    rival_init(16);
    int hold;
    rival_on_trade(0);  rival_record_signal(-1, 1, 99.0, 0);
    rival_on_trade(99.5);  rival_record_signal(+1, 2, 100.0, 0);
    rival_on_trade(100.5);
    check("SELL while flat ignored, open BUY: P&L = -100", rival_pnl(1000.0, NULL, &hold), -100.0);
    check("  ... and holding flag is set", hold, 1.0);
    rival_report("selftest");
    rival_free();

    printf(failures ? "\n%d TEST(S) FAILED\n" : "\nALL TESTS PASSED\n", failures);
    return failures != 0;
}
