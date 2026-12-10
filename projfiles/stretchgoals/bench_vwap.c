#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "timing.h"

double vwap(double, double, double *, double *);
double vwap_asm(double, double, double *, double *);

#define N    10000000
#define RUNS 5

static double P[N], Q[N];
typedef double (*vfn)(double, double, double *, double *);

static int cmp(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static void bench(const char *name, vfn f) {
    double times[RUNS], chk = 0;
    for (int r = 0; r < RUNS; r++) {
        double pq = 0, qs = 0;
        chk = 0;
        uint64_t t0 = now_ns();
        for (int i = 0; i < N; i++) chk += f(P[i], Q[i], &pq, &qs);
        uint64_t t1 = now_ns();
        times[r] = (double)(t1 - t0);
    }
    qsort(times, RUNS, sizeof times[0], cmp);
    printf("%-10s median %.2f ms  %.2f ns/call  checksum %.8f\n",
           name, times[RUNS/2] / 1e6, times[RUNS/2] / N, chk);
}

int main(void) {
    srand(1);
    for (int i = 0; i < N; i++) {
        P[i] = 60000.0 + (rand() % 100000) / 100.0;
        Q[i] = 0.001 + (rand() % 100000) / 1e6;
    }
    bench("C vwap",   vwap);
    bench("asm vwap", vwap_asm);
    bench("C vwap",   vwap);       // run twice to expose warm-up effects
    bench("asm vwap", vwap_asm);
    return 0;
}