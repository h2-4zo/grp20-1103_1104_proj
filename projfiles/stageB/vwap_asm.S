// vwap_asm.S : hand-written AArch64 kernels for the VWAP sums (price*qty, qty)
//
// Works on Raspberry Pi OS (Linux, GNU as) and on Apple silicon (Mach-O).
// Build it as a .S file so the C preprocessor handles the symbol names:
//     gcc -O3 -c vwap_asm.S -o vwap_asm.o
//
// AArch64 calling convention used here (AAPCS64):
//   integer/pointer args in x0..x7, double args in d0..d7, double result in d0.
//   v0-v7 and v16-v31 are caller-saved, so these functions use only those and
//   need no stack.

#if defined(__APPLE__)
#  define FN(n) _##n
#else
#  define FN(n) n
#endif

        .text
        .p2align 4

// ---------------------------------------------------------------------------
// double vwap_update_asm(double p, double q, double *pq_sum, double *q_sum)
//   Same job as vwap() in the engine, one trade at a time:
//       *pq_sum += p*q;  *q_sum += q;  return *pq_sum / *q_sum;
//   d0 = p, d1 = q, x0 = pq_sum pointer, x1 = q_sum pointer
// ---------------------------------------------------------------------------
        .globl  FN(vwap_update_asm)
#if !defined(__APPLE__)
        .type   vwap_update_asm, %function
#endif
FN(vwap_update_asm):
        ldr     d2, [x0]                // d2 = pq_sum
        ldr     d3, [x1]                // d3 = q_sum
        fmadd   d2, d0, d1, d2          // d2 = p*q + pq_sum   (one fused instruction)
        fadd    d3, d3, d1              // d3 = q_sum + q
        str     d2, [x0]                // write pq_sum back
        str     d3, [x1]                // write q_sum back
        fdiv    d0, d2, d3              // return pq_sum / q_sum
        ret
#if !defined(__APPLE__)
        .size   vwap_update_asm, .-vwap_update_asm
#endif

// ---------------------------------------------------------------------------
// void vwap_sums_neon(const double *p, const double *q, size_t n,
//                     double *pq_out, double *q_out)
//   Batch version: *pq_out = sum(p[i]*q[i]),  *q_out = sum(q[i])
//   x0 = p, x1 = q, x2 = n, x3 = pq_out, x4 = q_out
//
//   NEON processes 2 doubles per instruction, and 8 elements per loop pass use
//   4 independent accumulators per sum. Independent accumulators hide the
//   latency of the floating-point add/fma, which a plain scalar loop cannot,
//   because the compiler must keep the additions in the original order.
//   The result can differ from the scalar loop in the last few bits.
// ---------------------------------------------------------------------------
        .globl  FN(vwap_sums_neon)
#if !defined(__APPLE__)
        .type   vwap_sums_neon, %function
#endif
FN(vwap_sums_neon):
        movi    v16.2d, #0              // pq accumulators v16..v19
        movi    v17.2d, #0
        movi    v18.2d, #0
        movi    v19.2d, #0
        movi    v20.2d, #0              // q accumulators v20..v23
        movi    v21.2d, #0
        movi    v22.2d, #0
        movi    v23.2d, #0
        lsr     x5, x2, #3              // x5 = number of full 8-element blocks
        cbz     x5, 2f                  // fewer than 8 elements: skip the vector loop
1:
        ldp     q0, q1, [x0], #32       // p[i..i+3]
        ldp     q2, q3, [x0], #32       // p[i+4..i+7]
        ldp     q4, q5, [x1], #32       // q[i..i+3]
        ldp     q6, q7, [x1], #32       // q[i+4..i+7]
        fmla    v16.2d, v0.2d, v4.2d    // pq0 += p*q (2 lanes)
        fmla    v17.2d, v1.2d, v5.2d
        fmla    v18.2d, v2.2d, v6.2d
        fmla    v19.2d, v3.2d, v7.2d
        fadd    v20.2d, v20.2d, v4.2d   // q0 += q (2 lanes)
        fadd    v21.2d, v21.2d, v5.2d
        fadd    v22.2d, v22.2d, v6.2d
        fadd    v23.2d, v23.2d, v7.2d
        subs    x5, x5, #1
        b.ne    1b
2:
        fadd    v16.2d, v16.2d, v17.2d  // combine the four pq accumulators
        fadd    v18.2d, v18.2d, v19.2d
        fadd    v16.2d, v16.2d, v18.2d
        faddp   d16, v16.2d             // add the two lanes -> d16 = sum(p*q)
        fadd    v20.2d, v20.2d, v21.2d  // combine the four q accumulators
        fadd    v22.2d, v22.2d, v23.2d
        fadd    v20.2d, v20.2d, v22.2d
        faddp   d20, v20.2d             // d20 = sum(q)
        and     x5, x2, #7              // 0..7 elements left over
        cbz     x5, 4f
3:
        ldr     d0, [x0], #8            // scalar tail
        ldr     d1, [x1], #8
        fmadd   d16, d0, d1, d16
        fadd    d20, d20, d1
        subs    x5, x5, #1
        b.ne    3b
4:
        str     d16, [x3]               // *pq_out
        str     d20, [x4]               // *q_out
        ret
#if !defined(__APPLE__)
        .size   vwap_sums_neon, .-vwap_sums_neon
        .section .note.GNU-stack,"",%progbits
#endif
