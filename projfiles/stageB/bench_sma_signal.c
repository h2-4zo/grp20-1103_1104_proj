/* bench_sma_signal.c : C -O3 versus hand-written AArch64 for update_sma_running()
 * and signal_check() (the crossover logic).
 *
 * Build and run:   ./build_run_sma.sh [csv_file | -] [max_trades]
 * With "-" or no csv_file it uses synthetic prices so it runs anywhere.
 * BENCH_QUICK=1 shortens the timing loops (only useful to test correctness).
 * BENCH_ONLY=sma | signal | pipeline runs just that part (unset = everything).
 *
 *   1. self-tests: C and assembly agree bit for bit (SMA buffers/sums, and the
 *      signal, counts and state after every step)
 *   2. update_sma_running: C, C with restrict, assembly
 *   3. signal_check: C versus assembly
 *   4. whole pipeline (short SMA, long SMA, divide, signal) for 5 combinations
 */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sma_signal.h"

#define SW 35       /* short window, same as the engine */
#define LW 200      /* long window */

_Static_assert(offsetof(SigState, prev_d) == 0 && offsetof(SigState, has_prev_d) == 8 &&
               offsetof(SigState, buy_count) == 12 && offsetof(SigState, sell_count) == 16,
               "SigState layout must match sma_signal_asm.S");

typedef void (*sma_fn)(double, int, double *, double *, int);
typedef void (*sig_fn)(double, double, int *, SigState *);

static uint64_t now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static int cmp_d(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static double median7(double *v)
{
    qsort(v, 7, sizeof(double), cmp_d);
    return v[3];
}

static int same_bits(double a, double b) { return memcmp(&a, &b, sizeof a) == 0; }

static int same_state(const SigState *a, const SigState *b)
{
    return same_bits(a->prev_d, b->prev_d) && a->has_prev_d == b->has_prev_d &&
           a->buy_count == b->buy_count && a->sell_count == b->sell_count;
}

static uint64_t rng_state = 88172645463325252ull;
static uint64_t rng(void)
{
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 7; rng_state ^= rng_state << 17;
    return rng_state;
}

/* ---- data ---------------------------------------------------------------- */
static size_t load_prices(const char *path, double *p, size_t max)
{
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    char line[256];
    size_t n = 0;
    while (n < max && fgets(line, sizeof line, f))
        if (sscanf(line, "%*[^,],%lf", &p[n]) == 1) n++;       /* column 2 = price */
    fclose(f);
    return n;
}

static void make_prices(double *p, size_t n)
{
    double price = 77000.0;
    for (size_t i = 0; i < n; i++) {
        price += ((double)(rng() % 2001) - 1000.0) / 100.0 * 0.05;
        p[i] = (double)(long long)(price * 100.0) / 100.0;       /* 2 decimals */
    }
}

/* ---- 1. self-tests --------------------------------------------------------- */
static int test_sma(void)
{
    int windows[] = {1, 2, 3, 35, 200};
    int ok = 1;
    for (int w = 0; w < 5; w++) {
        int W = windows[w];
        double bc[LW] = {0}, br[LW] = {0}, ba[LW] = {0};
        double sc = 0, sr = 0, sa = 0;
        for (int i = 0; i < 20000; i++) {
            double price = 77000.0 + (double)(rng() % 100000) / 100.0;
            int tc = i + 1;                                   /* engine starts at 1 */
            update_sma_running_c(price, tc, bc, &sc, W);
            update_sma_running_c_restrict(price, tc, br, &sr, W);
            update_sma_running_asm(price, tc, ba, &sa, W);
            if (!same_bits(sc, sa) || !same_bits(sc, sr) ||
                memcmp(bc, ba, sizeof(double) * W) != 0 || memcmp(bc, br, sizeof(double) * W) != 0) {
                printf("SMA SELF-TEST FAIL window=%d step=%d\n", W, i);
                ok = 0;
                break;
            }
        }
    }
    printf("self-test update_sma_running (5 window sizes, 20000 steps each): %s\n", ok ? "PASS" : "FAIL");
    return ok;
}

static int test_signal(void)
{
    static const double deltas[] = {-3e-3, -1e-6, -5e-7, 0.0, 5e-7, 1e-6, 3e-3, 2.5, -2.5};
    SigState sc = {0}, sa = {0};
    int ok = 1, signals = 0;
    for (int i = 0; i < 200000; i++) {
        double s = 77000.0 + (double)(rng() % 1000) / 100.0;
        double l = s - deltas[rng() % 9];
        int gc = 0, ga = 0;
        signal_check_c(s, l, &gc, &sc);
        signal_check_asm(s, l, &ga, &sa);
        if (gc != ga || !same_state(&sc, &sa)) {
            printf("SIGNAL SELF-TEST FAIL at step %d: c(sig=%d buy=%d sell=%d) asm(sig=%d buy=%d sell=%d)\n",
                   i, gc, sc.buy_count, sc.sell_count, ga, sa.buy_count, sa.sell_count);
            ok = 0;
            break;
        }
        signals += gc != 0;
    }
    printf("self-test signal_check (200000 steps, %d signals, ties and sub-1e-6 noise included): %s\n",
           signals, ok ? "PASS" : "FAIL");
    return ok;
}

/* ---- 2. update_sma_running ------------------------------------------------- */
static double run_sma(sma_fn f, const double *p, size_t n, int reps, double *sum_out)
{
    double buf[LW], sum = 0.0;
    uint64_t t0 = now_ns();
    for (int r = 0; r < reps; r++) {
        memset(buf, 0, sizeof buf);
        sum = 0.0;
        for (size_t i = 0; i < n; i++) f(p[i], (int)(i + 1), buf, &sum, LW);
    }
    uint64_t t1 = now_ns();
    *sum_out = sum;
    return (double)(t1 - t0) / ((double)n * reps);
}

/* ---- 3. signal_check -------------------------------------------------------- */
static double run_sig(sig_fn g, const double *sm, const double *lm, size_t start, size_t n,
                      int reps, SigState *st_out, long *sigsum)
{
    SigState st = {0};
    long acc = 0;
    uint64_t t0 = now_ns();
    for (int r = 0; r < reps; r++) {
        memset(&st, 0, sizeof st);
        acc = 0;
        for (size_t i = start; i < n; i++) {
            int sig = 0;
            g(sm[i], lm[i], &sig, &st);
            acc += sig;
        }
    }
    uint64_t t1 = now_ns();
    *st_out = st;
    *sigsum = acc;
    return (double)(t1 - t0) / ((double)(n - start) * reps);
}

/* ---- 4. whole pipeline, like the engine's main loop -------------------------- */
static double run_pipeline(sma_fn f, sig_fn g, const double *p, size_t n,
                           SigState *st_out, double *ss_out, double *ls_out)
{
    double sbuf[SW] = {0}, lbuf[LW] = {0};
    double ss = 0.0, ls = 0.0, ssma = 0.0, lsma = 0.0;
    SigState st = {0};
    uint64_t t0 = now_ns();
    for (size_t i = 0; i < n; i++) {
        int tc = (int)(i + 1);
        f(p[i], tc, sbuf, &ss, SW);
        if (tc >= SW) ssma = ss / SW;
        f(p[i], tc, lbuf, &ls, LW);
        if (tc >= LW) lsma = ls / LW;
        int sig = 0;
        if (tc >= LW) g(ssma, lsma, &sig, &st);
    }
    uint64_t t1 = now_ns();
    *st_out = st; *ss_out = ss; *ls_out = ls;
    return (double)(t1 - t0) / (double)n;
}

int main(int argc, char **argv)
{
    const char *csv = (argc > 1 && strcmp(argv[1], "-") != 0) ? argv[1] : NULL;
    size_t maxn = (argc > 2) ? (size_t)atol(argv[2]) : 9000000;
    if (maxn < 8192) maxn = 8192;
    int quick = getenv("BENCH_QUICK") != NULL;

    double *p = malloc(maxn * sizeof(double));
    double *sm = malloc(maxn * sizeof(double));
    double *lm = malloc(maxn * sizeof(double));
    if (!p || !sm || !lm) { perror("malloc"); return 1; }
    size_t n = csv ? load_prices(csv, p, maxn) : (make_prices(p, maxn), maxn);
    printf("data: %s, %zu trades\n", csv ? csv : "synthetic", n);
    if (n < 8192) { printf("need at least 8192 trades\n"); return 1; }

    const char *only = getenv("BENCH_ONLY");
    int do_sma  = !only || strcmp(only, "sma") == 0;
    int do_sig  = !only || strcmp(only, "signal") == 0;
    int do_pipe = !only || strcmp(only, "pipeline") == 0;
    if (only && !do_sma && !do_sig && !do_pipe) {
        printf("BENCH_ONLY must be sma, signal or pipeline\n");
        return 1;
    }
    printf("section: %s\n", only ? only : "all");

    int tests_ok = 1;
    if (do_sma  || do_pipe) tests_ok &= test_sma();
    if (do_sig  || do_pipe) tests_ok &= test_signal();
    if (!tests_ok) return 1;

    if (do_sma) {
    /* ---- update_sma_running ---- */
    const size_t small = 4096;
    int reps = quick ? 2 : 1000;
    double s_c, s_r, s_a, t[3][7];
    sma_fn sf[3] = {update_sma_running_c, update_sma_running_c_restrict, update_sma_running_asm};
    for (int k = 0; k < 7; k++)
        for (int v = 0; v < 3; v++) {
            double s;
            t[v][k] = run_sma(sf[v], p, small, reps, &s);
            if (v == 0) s_c = s; else if (v == 1) s_r = s; else s_a = s;
        }
    double m_c = median7(t[0]), m_r = median7(t[1]), m_a = median7(t[2]);
    printf("\n== update_sma_running (window %d, ns per call, median of 7) ==\n", LW);
    printf("C  -O3                 : %7.3f ns\n", m_c);
    printf("C  -O3 with restrict   : %7.3f ns   (%.2fx vs C)\n", m_r, m_c / m_r);
    printf("asm                    : %7.3f ns   (%.2fx vs C)\n", m_a, m_c / m_a);
    printf("final sums identical (bit for bit): asm %s, restrict %s\n",
           same_bits(s_c, s_a) ? "yes" : "NO", same_bits(s_c, s_r) ? "yes" : "NO");

    }

    if (do_sig) {
    /* ---- signal_check: precompute the two SMAs with the C code ---- */
    {
        double sbuf[SW] = {0}, lbuf[LW] = {0}, ss = 0, ls = 0, ssma = 0, lsma = 0;
        for (size_t i = 0; i < n; i++) {
            int tc = (int)(i + 1);
            update_sma_running_c(p[i], tc, sbuf, &ss, SW);
            if (tc >= SW) ssma = ss / SW;
            update_sma_running_c(p[i], tc, lbuf, &ls, LW);
            if (tc >= LW) lsma = ls / LW;
            sm[i] = ssma; lm[i] = lsma;
        }
    }
    size_t sig_n = n < 1000000 ? n : 1000000;            /* a slice is enough for timing */
    int sreps = quick ? 1 : 20;
    SigState stc, sta;
    long sgc, sga;
    double tc7[7], ta7[7];
    for (int k = 0; k < 7; k++) {
        tc7[k] = run_sig(signal_check_c, sm, lm, LW - 1, sig_n, sreps, &stc, &sgc);
        ta7[k] = run_sig(signal_check_asm, sm, lm, LW - 1, sig_n, sreps, &sta, &sga);
    }
    double sc_m = median7(tc7), sa_m = median7(ta7);
    printf("\n== signal_check (ns per call, median of 7) ==\n");
    printf("C  -O3                 : %7.3f ns\n", sc_m);
    printf("asm                    : %7.3f ns   (%.2fx vs C)\n", sc_m / sa_m * 0 + sa_m, sc_m / sa_m);
    printf("BUY/SELL counts: C %d/%d, asm %d/%d; same state and signal sum: %s\n",
           stc.buy_count, stc.sell_count, sta.buy_count, sta.sell_count,
           (same_state(&stc, &sta) && sgc == sga) ? "yes" : "NO");

    }

    if (do_pipe) {
    /* ---- whole pipeline ---- */
    struct { const char *name; sma_fn f; sig_fn g; } combos[5] = {
        {"C sma + C signal (original)",   update_sma_running_c,          signal_check_c},
        {"C restrict sma + C signal",     update_sma_running_c_restrict, signal_check_c},
        {"asm sma + C signal",            update_sma_running_asm,        signal_check_c},
        {"C sma + asm signal",            update_sma_running_c,          signal_check_asm},
        {"asm sma + asm signal",          update_sma_running_asm,        signal_check_asm},
    };
    printf("\n== whole pipeline over %zu trades (ns per trade, median of 7) ==\n", n);
    SigState ref_st = {0}; double ref_ss = 0, ref_ls = 0;
    double base = 0;
    for (int c = 0; c < 5; c++) {
        double tt[7];
        SigState st; double ss, ls;
        for (int k = 0; k < 7; k++) {
            tt[k] = run_pipeline(combos[c].f, combos[c].g, p, quick ? 20000 : n, &st, &ss, &ls);
            if (quick) break;
        }
        double m = quick ? tt[0] : median7(tt);
        if (c == 0) { ref_st = st; ref_ss = ss; ref_ls = ls; base = m; }
        int same = same_state(&ref_st, &st) && same_bits(ref_ss, ss) && same_bits(ref_ls, ls);
        printf("%-30s : %7.3f ns/trade   (%.2fx vs original)   BUY/SELL %d/%d   identical results: %s\n",
               combos[c].name, m, base / m, st.buy_count, st.sell_count, same ? "yes" : "NO");
    }
    }
    free(p); free(sm); free(lm);
    return 0;
}
