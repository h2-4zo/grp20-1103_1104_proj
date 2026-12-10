#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "rivalbot.h"

typedef struct {
    long long idx;         /* trade index of the triggering trade          */
    int       type;        /* +1 BUY, -1 SELL                              */
    double    price_now;   /* price of the triggering trade (we win)       */
    double    price_next;  /* price of the next trade       (rival wins)   */
    uint64_t  react_ns;    /* processing time of the triggering trade      */
} SignalRec;

static SignalRec *sigs = NULL;
static size_t n_sigs = 0, cap_sigs = 0, dropped = 0;
static int pending = 0;    /* 1 = last signal still waiting for its next price */

void rival_init(size_t capacity)
{
    sigs = malloc(capacity * sizeof *sigs);
    if (sigs == NULL) { perror("rival_init"); exit(1); }
    cap_sigs = capacity;
    n_sigs = 0;
    dropped = 0;
    pending = 0;
}

void rival_free(void)
{
    free(sigs);
    sigs = NULL;
    n_sigs = cap_sigs = dropped = 0;
    pending = 0;
}

void rival_on_trade(double price)
{
    if (pending) {
        sigs[n_sigs - 1].price_next = price;
        pending = 0;
    }
}

void rival_record_signal(int type, long long idx, double price, uint64_t react_ns)
{
    if (n_sigs >= cap_sigs) { dropped++; return; }   /* never realloc in the timed loop */
    sigs[n_sigs].idx        = idx;
    sigs[n_sigs].type       = type;
    sigs[n_sigs].price_now  = price;
    sigs[n_sigs].price_next = price;   /* fallback if the signal is the very last trade */
    sigs[n_sigs].react_ns   = react_ns;
    n_sigs++;
    pending = 1;
}

double rival_pnl(double R_ns, int *won, int *holding)
{
    double pnl = 0.0;
    int hold = 0, w = 0;

    for (size_t k = 0; k < n_sigs; k++) {
        int we_win = (double)sigs[k].react_ns < R_ns;     /* strictly shorter wins */
        double p = we_win ? sigs[k].price_now : sigs[k].price_next;
        w += we_win;

        if (sigs[k].type > 0 && !hold)      { pnl -= p; hold = 1; }   /* BUY 1 BTC  */
        else if (sigs[k].type < 0 && hold)  { pnl += p; hold = 0; }   /* SELL 1 BTC */
        /* BUY while holding, or SELL while flat: ignored */
    }
    if (won) *won = w;
    if (holding) *holding = hold;
    return pnl;
}

static int cmp_u64(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

void rival_report(const char *label)
{
    if (n_sigs == 0) { printf("[rival] no signals recorded\n"); return; }

    /* ---- signature of the signal sequence: must match across versions ---- */
    unsigned long long hash = 1469598103934665603ULL;      /* FNV-1a */
    int buys = 0, sells = 0;
    for (size_t k = 0; k < n_sigs; k++) {
        hash ^= (unsigned long long)(sigs[k].idx * 2 + (sigs[k].type > 0));
        hash *= 1099511628211ULL;
        if (sigs[k].type > 0) buys++; else sells++;
    }

    /* ---- reaction-time statistics over the signal-triggering trades ---- */
    uint64_t *r = malloc(n_sigs * sizeof *r);
    double mean = 0.0;
    if (r) {
        for (size_t k = 0; k < n_sigs; k++) { r[k] = sigs[k].react_ns; mean += (double)r[k]; }
        mean /= (double)n_sigs;
        qsort(r, n_sigs, sizeof *r, cmp_u64);
    }

    printf("\n=== RIVAL BOT: %s ===\n", label);
    printf("Signals recorded  : %zu (BUY %d, SELL %d)%s\n", n_sigs, buys, sells,
        dropped ? "  ** SOME DROPPED: raise capacity **" : "");
    printf("Signal signature  : %016llx   (must be identical for every version)\n", hash);
    if (r) {
        printf("Reaction time ns  : min %llu | median %llu | mean %.1f | max %llu\n",
            (unsigned long long)r[0], (unsigned long long)r[n_sigs / 2], mean,
            (unsigned long long)r[n_sigs - 1]);
        free(r);
    }

    int won, hold;
    double pnl = rival_pnl(1000.0, &won, &hold);            /* standard R = 1 us */
    printf("At R = 1 us       : P&L %.2f USDT | signals won %d of %zu (%.1f%%)%s\n",
        pnl, won, n_sigs, 100.0 * won / (double)n_sigs,
        hold ? " | still holding 1 BTC at end" : "");

    /* ---- sweep R = 0.1 .. 100 us, 10 points per decade ---- */
    char path[128];
    snprintf(path, sizeof path, "rival_%s.dat", label);
    FILE *f = fopen(path, "w");
    if (f == NULL) { perror(path); return; }
    fprintf(f, "# R_us pnl signals_won\n");
    double R_us = 0.1;
    // for (int k = 0; k <= 30; k++) {
    //     int w;
    //     double p = rival_pnl(R_us * 1000.0, &w, NULL);
    //     fprintf(f, "%.4f %.2f %d\n", R_us, p, w);
    //     R_us *= 1.2589254117941673;                          /* 10^(1/10) */
    // }
    for (int k = 0; k <= 30; k++) {
    double nominal_R_ns = 100.0 * pow(10.0, k / 10.0);
    uint64_t R_ns = (uint64_t)llround(nominal_R_ns);

    int w;
    double p = rival_pnl((double)R_ns, &w, NULL);

    fprintf(f, "%.4f %.2f %d\n",
            (double)R_ns / 1000.0, p, w);
    }
    fclose(f);
    printf("Sweep written to  : %s\n", path);
}
