/* bench_vwap.c : C -O3 versus hand-written AArch64 for the VWAP kernel.
 *
 * Build and run (Pi or Mac):   ./build_run.sh [csv_file] [max_trades]
 * With no csv_file it uses synthetic data so it runs anywhere.
 *
 * It does three things:
 *   1. self-test: asm results match the C results for many sizes (tail handling)
 *   2. per-trade kernel: vwap() in C versus vwap_update_asm
 *   3. batch kernel: sum(p*q), sum(q) in C -O3, C -O3 -ffast-math, and NEON asm,
 *      on a cache-resident slice and on the whole array
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* C versions (sums_c.c) */
void   sums_c(const double *, const double *, size_t, double *, double *);
void   sums_c_fast(const double *, const double *, size_t, double *, double *);
double vwap_c(double, double, double *, double *);
double vwap_c_restrict(double, double, double *, double *);
/* assembly versions (vwap_asm.S) */
void   vwap_sums_neon(const double *, const double *, size_t, double *, double *);
double vwap_update_asm(double, double, double *, double *);

typedef void (*sums_fn)(const double *, const double *, size_t, double *, double *);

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

/* ---- data ---------------------------------------------------------------- */
static size_t load_csv(const char *path, double *p, double *q, size_t max)
{
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    char line[256];
    size_t n = 0;
    while (n < max && fgets(line, sizeof line, f))
        if (sscanf(line, "%*[^,],%lf,%lf", &p[n], &q[n]) == 2) n++;   /* price, qty */
    fclose(f);
    return n;
}

static void make_synthetic(double *p, double *q, size_t n)
{
    uint64_t s = 88172645463325252ull;
    double price = 77000.0;
    for (size_t i = 0; i < n; i++) {
        s ^= s << 13; s ^= s >> 7; s ^= s << 17;            /* xorshift */
        price += ((double)(s % 2001) - 1000.0) / 100.0 * 0.01;
        p[i] = price;
        q[i] = 0.00007 + (double)((s >> 20) % 5000) / 10000.0;
    }
}

/* ---- 1. self-test ---------------------------------------------------------- */
static int self_test(const double *p, const double *q, size_t nmax)
{
    size_t sizes[] = {0, 1, 2, 7, 8, 9, 15, 16, 17, 31, 100, 1000, 4099};
    int ok = 1;
    for (size_t k = 0; k < sizeof sizes / sizeof sizes[0]; k++) {
        size_t n = sizes[k] <= nmax ? sizes[k] : nmax;
        double pc, qc, pa, qa;
        sums_c(p, q, n, &pc, &qc);
        vwap_sums_neon(p, q, n, &pa, &qa);
        double ep = fabs(pc - pa) / (fabs(pc) + 1e-300);
        double eq = fabs(qc - qa) / (fabs(qc) + 1e-300);
        if (ep > 1e-12 || eq > 1e-12) {
            printf("SELF-TEST FAIL n=%zu  pq rel.err %.3g  q rel.err %.3g\n", n, ep, eq);
            ok = 0;
        }
    }
    printf("self-test (13 sizes incl. tails 0..7): %s\n", ok ? "PASS" : "FAIL");
    return ok;
}

/* ---- 2. per-trade kernel --------------------------------------------------- */
/* mode 0 = C, 1 = assembly, 2 = C with restrict pointers */
static double run_per_trade(int mode, const double *p, const double *q,
                            size_t n, int reps, double *checksum)
{
    double chk = 0.0;
    uint64_t t0 = now_ns();
    for (int r = 0; r < reps; r++) {
        double pq = 0.0, qs = 0.0;
        for (size_t i = 0; i < n; i++)
            chk += mode == 1 ? vwap_update_asm(p[i], q[i], &pq, &qs)
                 : mode == 2 ? vwap_c_restrict(p[i], q[i], &pq, &qs)
                             : vwap_c(p[i], q[i], &pq, &qs);
    }
    uint64_t t1 = now_ns();
    *checksum = chk;
    return (double)(t1 - t0) / ((double)n * reps);
}

/* ---- 3. batch kernel -------------------------------------------------------- */
static double run_batch(sums_fn f, const double *p, const double *q, size_t n,
                        int reps, double *pq, double *qs)
{
    uint64_t t0 = now_ns();
    for (int r = 0; r < reps; r++) f(p, q, n, pq, qs);
    uint64_t t1 = now_ns();
    return (double)(t1 - t0) / ((double)n * reps);
}

static double median_batch(sums_fn f, const double *p, const double *q, size_t n,
                           int reps, double *pq, double *qs)
{
    double t[7];
    f(p, q, n, pq, qs);                       /* warm-up */
    for (int i = 0; i < 7; i++) t[i] = run_batch(f, p, q, n, reps, pq, qs);
    return median7(t);
}

int main(int argc, char **argv)
{
    const char *csv = (argc > 1 && strcmp(argv[1], "-") != 0) ? argv[1] : NULL;
    size_t maxn = (argc > 2) ? (size_t)atol(argv[2]) : 9000000;
    if (maxn < 8192) maxn = 8192;

    double *p = malloc(maxn * sizeof(double));
    double *q = malloc(maxn * sizeof(double));
    if (!p || !q) { perror("malloc"); return 1; }
    size_t n = csv ? load_csv(csv, p, q, maxn) : (make_synthetic(p, q, maxn), maxn);
    printf("data: %s, %zu trades\n", csv ? csv : "synthetic", n);
    if (n < 8192) { printf("need at least 8192 trades\n"); return 1; }

    if (!self_test(p, q, n)) return 1;

    const size_t small = 4096;                /* 2 arrays x 32 KB: stays in cache */
    int small_reps = 20000;
    double pq_a, qs_a, pq_b, qs_b;

    /* --- per-trade --- */
    double chk_c, chk_a, chk_r, tc[7], ta[7], tr[7];
    for (int i = 0; i < 7; i++) {
        tc[i] = run_per_trade(0, p, q, small, 200, &chk_c);
        ta[i] = run_per_trade(1, p, q, small, 200, &chk_a);
        tr[i] = run_per_trade(2, p, q, small, 200, &chk_r);
    }
    double per_c = median7(tc), per_a = median7(ta), per_r = median7(tr);
    printf("\n== per-trade vwap() (what the engine calls once per trade) ==\n");
    printf("C  -O3 vwap_c            : %7.3f ns/trade\n", per_c);
    printf("C  -O3 with restrict     : %7.3f ns/trade   (%.2fx vs C)\n", per_r, per_c / per_r);
    printf("asm vwap_update_asm      : %7.3f ns/trade   (%.2fx vs C)\n", per_a, per_c / per_a);
    printf("VWAP checksum identical (bit for bit): asm %s, restrict %s\n",
           memcmp(&chk_c, &chk_a, sizeof chk_c) == 0 ? "yes" : "NO",
           memcmp(&chk_c, &chk_r, sizeof chk_c) == 0 ? "yes" : "NO");

    /* --- batch --- */
    printf("\n== batch sum(p*q), sum(q): ns per element (median of 7) ==\n");
    printf("%-26s %12s %12s\n", "kernel", "4096 (cache)", "all (memory)");
    struct { const char *name; sums_fn f; } k[3] = {
        {"C -O3 (strict order)", sums_c},
        {"C -O3 -ffast-math", sums_c_fast},
        {"asm NEON, 4 accumulators", vwap_sums_neon},
    };
    double ref_pq = 0, ref_q = 0;
    for (int i = 0; i < 3; i++) {
        double a = median_batch(k[i].f, p, q, small, small_reps, &pq_a, &qs_a);
        double b = median_batch(k[i].f, p, q, n, 3, &pq_b, &qs_b);
        printf("%-26s %12.3f %12.3f\n", k[i].name, a, b);
        if (i == 0) { ref_pq = pq_b; ref_q = qs_b; }
        else printf("   rel. difference of sum(p*q) vs strict C: %.2e\n",
                    fabs(pq_b - ref_pq) / fabs(ref_pq));
    }
    (void)ref_q;
    return 0;
}
