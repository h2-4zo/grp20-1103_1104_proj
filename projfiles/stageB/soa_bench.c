/* soa_bench.c - one-field test: AoS vs SoA.
   Both loops do the same work (add up the price of every trade), but read the
   prices from a different layout. This loop does almost no arithmetic, so its
   speed is set by how much memory it has to read. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../timing.h"

#define N       8928944UL     /* same number of trades as stress_full.csv */
#define REPEATS 7

typedef struct { long long ts; long long price; double qty; int is_buy; int signal; } TradeAoS;

static int cmp_d(const void *a, const void *b){ double x=*(const double*)a, y=*(const double*)b; return (x>y)-(x<y); }
static double median(double *v, int n){ qsort(v, n, sizeof *v, cmp_d); return v[n/2]; }

static long long run_aos(const TradeAoS * restrict t, size_t n)
{
    long long sum = 0;
    for (size_t i = 0; i < n; i++) sum += t[i].price;
    return sum;
}

static long long run_soa(const long long * restrict price, size_t n)
{
    long long sum = 0;
    for (size_t i = 0; i < n; i++) sum += price[i];
    return sum;
}

int main(void)
{
    TradeAoS  *aos   = malloc(N * sizeof *aos);
    long long *price = malloc(N * sizeof *price);
    if (!aos || !price) { perror("malloc"); return 1; }

    unsigned long long x = 12345;
    for (size_t i = 0; i < N; i++) {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        long long p = 10000 + (long long)((x >> 33) % 5000);
        aos[i].price = p;  aos[i].ts = (long long)i;  aos[i].qty = 1.0;
        aos[i].is_buy = 0; aos[i].signal = 0;
        price[i] = p;
    }

    double ta[REPEATS], ts_[REPEATS];
    long long ca = 0, cs = 0;
    for (int r = 0; r < REPEATS; r++) {
        uint64_t a = now_ns(); ca = run_aos(aos, N);   uint64_t b = now_ns();
        cs = run_soa(price, N);                        uint64_t c = now_ns();
        ta[r] = (double)(b - a) / N;
        ts_[r] = (double)(c - b) / N;
    }
    printf("Checksums equal : %s\n", ca == cs ? "yes" : "NO");
    printf("AoS (32 B per trade, price read from struct) : %.3f ns/trade\n", median(ta, REPEATS));
    printf("SoA ( 8 B per trade, price read from array)  : %.3f ns/trade\n", median(ts_, REPEATS));
    printf("Speed-up SoA over AoS : %.2fx\n", median(ta, REPEATS) / median(ts_, REPEATS));
    free(aos); free(price);
    return 0;
}
