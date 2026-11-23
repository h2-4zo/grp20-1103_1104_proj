#include <stdio.h>
#include <stdlib.h>
#include "../timing.h"
#include "../trade_io.c"
#include <math.h>

#define SHORT_WINDOW 35
#define LONG_WINDOW 200
#define MAX_TRADES 10000000

static double prices[MAX_TRADES], qtys[MAX_TRADES];
static long long stamps[MAX_TRADES];

/* Naive SMA: re-adds the whole window every trade (same as stageA.c) */
static double window_sum(double price, int i, double buf[], int window)
{
    buf[i % window] = price;
    double sum = 0;
    for (int k = 0; k < window; k++) sum += buf[k];
    return sum;
}

/* One full pass over all trades. No printing, no file writing. */
static void run(int n, int *buys, int *sells, double *final_vwap,
                double *vwap_chk, int *bars, double *ohlc_chk)
{
    double short_buf[SHORT_WINDOW] = {0}, long_buf[LONG_WINDOW] = {0};
    double pq = 0, q_sum = 0, prev_d = 0;
    int has_prev = 0;
    long long cur_sec = -1;
    double o = 0, h = 0, l = 0, c = 0;
    int cnt = 0;

    *buys = *sells = *bars = 0;
    *vwap_chk = *ohlc_chk = 0;

    for (int i = 0; i < n; i++) {
        double p = prices[i], q = qtys[i];

        pq += p * q;                       /* VWAP */
        q_sum += q;
        *vwap_chk += pq / q_sum;

        long long sec = stamps[i] / 1000000;   /* OHLC */
        if (cnt > 0 && sec == cur_sec) {
            if (p > h) h = p;
            if (p < l) l = p;
            c = p;
            cnt++;
        } else {
            if (cnt > 0) { (*bars)++; *ohlc_chk += o + h + l + c; }
            cur_sec = sec;
            o = h = l = c = p;
            cnt = 1;
        }

        double s_sum = window_sum(p, i, short_buf, SHORT_WINDOW);   /* SMA */
        double l_sum = window_sum(p, i, long_buf, LONG_WINDOW);

        if (i + 1 >= LONG_WINDOW) {        /* signal */
            double d = s_sum / SHORT_WINDOW - l_sum / LONG_WINDOW;
            if (fabs(d) < 1e-6) d = 0.0;
            if (has_prev) {
                if (prev_d <= 0 && d > 0) (*buys)++;
                else if (prev_d >= 0 && d < 0) (*sells)++;
            }
            prev_d = d;
            has_prev = 1;
        }
    }
    if (cnt > 0) { (*bars)++; *ohlc_chk += o + h + l + c; }
    *final_vwap = pq / q_sum;
}

int main(int argc, char *argv[])
{
    if (argc < 2) { printf("Usage: %s file.csv\n", argv[0]); return 1; }

    /* Load everything first. This is NOT timed. */
    open_trades(argv[1]);
    int n = 0;
    while (next_trade() && n < MAX_TRADES) {
        prices[n] = trade_price();
        qtys[n] = trade_qty();
        stamps[n] = trade_time();
        n++;
    }
    close_trades();

    /* Time the compute 5 times */
    double secs[5];
    int buys, sells, bars;
    double fv, vchk, ochk;
    for (int r = 0; r < 5; r++) {
        long long t0 = now_ns();
        run(n, &buys, &sells, &fv, &vchk, &bars, &ochk);
        long long t1 = now_ns();
        secs[r] = (double)(t1 - t0) / 1e9;
    }

    /* Median of 5: sort, then take the middle */
    for (int a = 0; a < 5; a++)
        for (int b = a + 1; b < 5; b++)
            if (secs[b] < secs[a]) { double t = secs[a]; secs[a] = secs[b]; secs[b] = t; }
    double med = secs[2];

    printf("=== C naive ===\n");
    printf("Processed Trades : %d\n", n);
    printf("BUY Signals      : %d\n", buys);
    printf("SELL Signals     : %d\n", sells);
    printf("Final VWAP       : %.8f\n", fv);
    printf("VWAP Checksum    : %.8f\n", vchk);
    printf("Total OHLC Bars  : %d\n", bars);
    printf("OHLC Checksum    : %.8f\n", ochk);
    printf("Compute (median) : %.3f ms\n", med * 1000);
    printf("Time per trade   : %.1f ns\n", med * 1e9 / n);
    printf("Throughput       : %.0f trades/s\n", n / med);
    return 0;
}