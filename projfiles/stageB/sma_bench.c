/* sma_bench.c - correctness check and timing of update_sma_running:
   plain C (open_trades.c), C with restrict, and the assembly (sma_asm.S) */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "timing.h"
#include "open_trades.h"

void update_sma_running_asm(double price, int trade_count,
                            double *buf, double *sum, int window);

/* C with restrict: the best the compiler can do if told the pointers differ */
__attribute__((noinline))
void update_sma_running_restrict(double price, int trade_count,
                                 double *restrict buf, double *restrict sum,
                                 int window)
{
    int index = trade_count % window;
    *sum -= buf[index];
    buf[index] = price;
    *sum += price;
}

typedef void (*sma_fn)(double, int, double *, double *, int);

#define NPRICES 4096
#define CALLS   10000000
#define REPEATS 7
static double prices[NPRICES];

/* run f and the plain C version side by side: sum and buffer must be identical */
static int same_as_c(sma_fn f, int window)
{
    double ba[200] = {0}, bb[200] = {0}, sa = 0.0, sb = 0.0;
    for (int tc = 1; tc <= 20000; tc++) {
        double p = prices[tc % NPRICES];
        update_sma_running(p, tc, ba, &sa, window);
        f(p, tc, bb, &sb, window);
    }
    return memcmp(&sa, &sb, sizeof sa) == 0 &&
           memcmp(ba, bb, (size_t)window * sizeof(double)) == 0;
}

/* time CALLS calls with window 200 (our long window), in ms */
static double time_ms(sma_fn f)
{
    double buf[200] = {0}, sum = 0.0;
    uint64_t t0 = now_ns();
    for (int i = 1; i <= CALLS; i++)
        f(prices[i & (NPRICES - 1)], i, buf, &sum, 200);
    uint64_t t1 = now_ns();
    if (sum == -1.0) puts("");          /* keeps the loop from being removed */
    return (double)(t1 - t0) / 1e6;
}

int main(void)
{
    for (int i = 0; i < NPRICES; i++)
        prices[i] = 77000.0 + (double)((i * 37) % 2000) / 100.0;

    int windows[] = {1, 2, 3, 5, 35, 200}, ok = 1;
    for (int w = 0; w < 6; w++)
        if (!same_as_c(update_sma_running_asm, windows[w]) ||
            !same_as_c(update_sma_running_restrict, windows[w]))
            ok = 0;
    printf("Correctness (sum and buffer identical to C, bit for bit): %s\n",
           ok ? "PASS" : "FAIL");
    if (!ok) return 1;

    sma_fn fn[3] = {update_sma_running, update_sma_running_restrict,
                    update_sma_running_asm};
    const char *name[3] = {"C -O3", "C -O3 restrict", "Assembly"};
    double t[3][REPEATS];

    for (int r = 0; r < REPEATS; r++)           /* alternate the versions */
        for (int k = 0; k < 3; k++)
            t[k][r] = time_ms(fn[k]);

    printf("\n%-16s %12s %12s\n", "Version", "ms per 1e7", "ns per call");
    for (int k = 0; k < 3; k++) {
        for (int i = 1; i < REPEATS; i++) {     /* insertion sort */
            double v = t[k][i]; int j = i - 1;
            while (j >= 0 && t[k][j] > v) { t[k][j + 1] = t[k][j]; j--; }
            t[k][j + 1] = v;
        }
        double med = t[k][REPEATS / 2];
        printf("%-16s %12.3f %12.3f\n", name[k], med, med * 1e6 / CALLS);
    }
    return 0;
}
