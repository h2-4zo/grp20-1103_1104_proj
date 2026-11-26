// sma_asm.S - hand-written AArch64 running-sum SMA update
//
// void update_sma_running_asm(double price, int trade_count,
//                             double *buf, double *sum, int window);
//   d0 = price, w0 = trade_count, x1 = buf, x2 = sum, w3 = window
//
// C version:  index = trade_count % window;
//             *sum -= buf[index];  buf[index] = price;  *sum += price;

#if defined(__APPLE__)
#define FN(name) _##name
#else
#define FN(name) name
#endif

        .text
        .align 2
        .globl FN(update_sma_running_asm)
FN(update_sma_running_asm):
        sdiv    w4, w0, w3              // w4 = trade_count / window
        msub    w4, w4, w3, w0          // w4 = trade_count - w4 * window = index
        add     x5, x1, w4, sxtw #3     // x5 = &buf[index]  (8 bytes per double)
        ldr     d1, [x2]                // d1 = *sum
        ldr     d2, [x5]                // d2 = buf[index], the oldest price
        fsub    d1, d1, d2              // d1 = *sum - oldest
        str     d0, [x5]                // buf[index] = price
        fadd    d1, d1, d0              // d1 = d1 + price
        str     d1, [x2]                // *sum = d1  (one load, one store)
        ret