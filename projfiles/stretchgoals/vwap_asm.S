// double vwap_asm(double p, double q, double *pq_sum, double *q_sum)
// d0=p  d1=q  x0=pq_sum  x1=q_sum
#ifdef __APPLE__
  #define SYM(x) _##x
#else
  #define SYM(x) x
#endif
    .text
    .p2align 2
    .globl SYM(vwap_asm)
SYM(vwap_asm):
    ldr   d2, [x0]
    fmadd d2, d0, d1, d2      // pq += p*q
    str   d2, [x0]
    ldr   d3, [x1]
    fadd  d3, d3, d1          // q_sum += q
    str   d3, [x1]
    fdiv  d0, d2, d3          // return pq/q
    ret