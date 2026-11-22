/* sums_c.c : the C reference kernels, compiled separately from the benchmark so
 * the compiler cannot inline them into the timing loop.
 *
 * Build it twice:
 *   gcc -O3 -c sums_c.c -o sums_c.o                              (normal -O3)
 *   gcc -O3 -ffast-math -DFAST -c sums_c.c -o sums_c_fast.o      (allowed to reorder sums)
 */
#include <stddef.h>

#ifdef FAST
#define NAME(x) x##_fast
#else
#define NAME(x) x
#endif

/* Batch: sum of p*q and sum of q. The additions must stay in order. */
__attribute__((noinline))
void NAME(sums_c)(const double *p, const double *q, size_t n,
                  double *pq_out, double *q_out)
{
    double pq = 0.0, qs = 0.0;
    for (size_t i = 0; i < n; i++) {
        pq += p[i] * q[i];
        qs += q[i];
    }
    *pq_out = pq;
    *q_out = qs;
}

/* Per trade: the same job as vwap() in the engine. */
__attribute__((noinline))
double NAME(vwap_c)(double p, double q, double *pq_sum, double *q_sum)
{
    *pq_sum += p * q;
    *q_sum += q;
    return *pq_sum / *q_sum;
}

/* Same function, but we promise the compiler that the two pointers never point
 * to the same memory (restrict). Without this promise the compiler must assume
 * that writing *q_sum could change *pq_sum, so it reloads *pq_sum from memory
 * before the divide. */
__attribute__((noinline))
double NAME(vwap_c_restrict)(double p, double q,
                             double *restrict pq_sum, double *restrict q_sum)
{
    *pq_sum += p * q;
    *q_sum += q;
    return *pq_sum / *q_sum;
}
