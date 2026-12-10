// sma_signal_asm.S : hand-written AArch64 versions of update_sma_running() and
// signal_check() from open_trades.c.
//
// Works on Raspberry Pi OS (Linux, GNU as) and on Apple silicon (Mach-O):
//     gcc -O3 -c sma_signal_asm.S -o sma_signal_asm.o
//
// AAPCS64: integer/pointer args in x0..x7 (w0..w7 for int), double args in
// d0..d7. These functions use only caller-saved registers and need no stack.

#if defined(__APPLE__)
#  define FN(n) _##n
#else
#  define FN(n) n
#endif

        .text
        .p2align 4

// ---------------------------------------------------------------------------
// void update_sma_running_asm(double price, int trade_count,
//                             double *buf, double *sum, int window)
//   d0 = price, w0 = trade_count, x1 = buf, x2 = sum, w3 = window
//       index = trade_count % window;
//       *sum -= buf[index];  buf[index] = price;  *sum += price;
//   The order of the floating-point operations is the same as the C code, so
//   the result is bit for bit identical.
// ---------------------------------------------------------------------------
        .globl  FN(update_sma_running_asm)
#if !defined(__APPLE__)
        .type   update_sma_running_asm, %function
#endif
FN(update_sma_running_asm):
        sdiv    w4, w0, w3              // w4 = trade_count / window
        msub    w4, w4, w3, w0          // w4 = trade_count - w4*window = trade_count % window
        add     x5, x1, w4, sxtw #3     // x5 = &buf[index]  (8 bytes per double)
        ldr     d1, [x2]                // d1 = *sum
        ldr     d2, [x5]                // d2 = buf[index]  (the price leaving the window)
        fsub    d1, d1, d2              // *sum -= buf[index]
        str     d0, [x5]                // buf[index] = price
        fadd    d1, d1, d0              // *sum += price
        str     d1, [x2]
        ret
#if !defined(__APPLE__)
        .size   update_sma_running_asm, .-update_sma_running_asm
#endif

// ---------------------------------------------------------------------------
// void signal_check_asm(double short_sma, double long_sma, int *signal, SigState *st)
//   d0 = short_sma, d1 = long_sma, x0 = signal, x1 = st
//   SigState: prev_d @0 (double), has_prev_d @8, buy_count @12, sell_count @16
//       d = short_sma - long_sma;  if (fabs(d) < 1e-6) d = 0;
//       if (has_prev_d) {
//           if      (prev_d <= 0 && d > 0) { buy_count++;  *signal =  1; }
//           else if (prev_d >= 0 && d < 0) { sell_count++; *signal = -1; }
//       }
//       prev_d = d;  has_prev_d = 1;
//   (*signal is only written when a signal is raised, as in the C code.)
// ---------------------------------------------------------------------------
        .globl  FN(signal_check_asm)
#if !defined(__APPLE__)
        .type   signal_check_asm, %function
#endif
FN(signal_check_asm):
        fsub    d2, d0, d1              // d = short_sma - long_sma
        fabs    d3, d2                  // |d|
        movz    x2, #0xED8D             // build the double 1e-6 = 0x3EB0C6F7A0B5ED8D
        movk    x2, #0xA0B5, lsl #16
        movk    x2, #0xC6F7, lsl #32
        movk    x2, #0x3EB0, lsl #48
        fmov    d4, x2
        movi    d5, #0                  // d5 = 0.0
        fcmp    d3, d4
        fcsel   d2, d5, d2, mi          // if (|d| < 1e-6) d = 0.0   (mi = ordered less-than)
        ldr     w2, [x1, #8]            // has_prev_d
        cbz     w2, 8f                  // no previous value yet: only store the state
        ldr     d6, [x1]                // prev_d
        fcmp    d6, #0.0
        b.hi    2f                      // not (prev_d <= 0): cannot be a BUY
        fcmp    d2, #0.0
        b.gt    5f                      // d > 0: BUY
2:                                      // SELL test: prev_d >= 0 && d < 0
        fcmp    d6, #0.0
        b.lt    8f                      // prev_d < 0: no signal
        fcmp    d2, #0.0
        b.pl    8f                      // not (d < 0): no signal
        ldr     w3, [x1, #16]           // sell_count++
        add     w3, w3, #1
        str     w3, [x1, #16]
        mov     w3, #-1
        str     w3, [x0]                // *signal = -1
        b       8f
5:                                      // BUY
        ldr     w3, [x1, #12]           // buy_count++
        add     w3, w3, #1
        str     w3, [x1, #12]
        mov     w3, #1
        str     w3, [x0]                // *signal = 1
8:
        str     d2, [x1]                // prev_d = d
        mov     w3, #1
        str     w3, [x1, #8]            // has_prev_d = 1
        ret
#if !defined(__APPLE__)
        .size   signal_check_asm, .-signal_check_asm
        .section .note.GNU-stack,"",%progbits
#endif
