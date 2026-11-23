	.build_version macos, 26, 0	sdk_version 26, 5
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_save_ohlc_bar                  ; -- Begin function save_ohlc_bar
	.p2align	2
_save_ohlc_bar:                         ; @save_ohlc_bar
	.cfi_startproc
; %bb.0:
	adrp	x8, _num_bars@PAGE
	ldrsw	x9, [x8, _num_bars@PAGEOFF]
	mov	w10, #24464                     ; =0x5f90
	movk	w10, #1, lsl #16
	cmp	w9, w10
	b.lt	LBB0_2
; %bb.1:
Lloh0:
	adrp	x8, ___stderrp@GOTPAGE
Lloh1:
	ldr	x8, [x8, ___stderrp@GOTPAGEOFF]
Lloh2:
	ldr	x3, [x8]
Lloh3:
	adrp	x0, l_.str@PAGE
Lloh4:
	add	x0, x0, l_.str@PAGEOFF
	mov	w1, #38                         ; =0x26
	mov	w2, #1                          ; =0x1
	b	_fwrite
LBB0_2:
Lloh5:
	adrp	x10, _ohlc_second@PAGE
Lloh6:
	ldr	x10, [x10, _ohlc_second@PAGEOFF]
	mov	w11, #48                        ; =0x30
Lloh7:
	adrp	x12, _bars@GOTPAGE
Lloh8:
	ldr	x12, [x12, _bars@GOTPAGEOFF]
	smaddl	x11, w9, w11, x12
Lloh9:
	adrp	x12, _ohlc_open@PAGE
Lloh10:
	ldr	d0, [x12, _ohlc_open@PAGEOFF]
Lloh11:
	adrp	x12, _ohlc_high@PAGE
Lloh12:
	add	x12, x12, _ohlc_high@PAGEOFF
Lloh13:
	adrp	x13, _ohlc_close@PAGE
Lloh14:
	add	x13, x13, _ohlc_close@PAGEOFF
	ld1.d	{ v0 }[1], [x12]
	str	x10, [x11]
Lloh15:
	adrp	x10, _ohlc_low@PAGE
Lloh16:
	ldr	d1, [x10, _ohlc_low@PAGEOFF]
	ld1.d	{ v1 }[1], [x13]
	stur	q1, [x11, #24]
	stur	q0, [x11, #8]
Lloh17:
	adrp	x10, _ohlc_trades@PAGE
Lloh18:
	ldr	w10, [x10, _ohlc_trades@PAGEOFF]
	str	w10, [x11, #40]
	add	w9, w9, #1
	str	w9, [x8, _num_bars@PAGEOFF]
	ret
	.loh AdrpAdd	Lloh3, Lloh4
	.loh AdrpLdrGotLdr	Lloh0, Lloh1, Lloh2
	.loh AdrpLdr	Lloh17, Lloh18
	.loh AdrpAdrp	Lloh15, Lloh17
	.loh AdrpLdr	Lloh15, Lloh16
	.loh AdrpAdd	Lloh13, Lloh14
	.loh AdrpAdd	Lloh11, Lloh12
	.loh AdrpAdrp	Lloh9, Lloh11
	.loh AdrpLdr	Lloh9, Lloh10
	.loh AdrpLdrGot	Lloh7, Lloh8
	.loh AdrpLdr	Lloh5, Lloh6
	.cfi_endproc
                                        ; -- End function
	.globl	_write_all_ohlc                 ; -- Begin function write_all_ohlc
	.p2align	2
_write_all_ohlc:                        ; @write_all_ohlc
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #112
	stp	x24, x23, [sp, #48]             ; 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             ; 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             ; 16-byte Folded Spill
	stp	x29, x30, [sp, #96]             ; 16-byte Folded Spill
	add	x29, sp, #96
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	.cfi_offset w21, -40
	.cfi_offset w22, -48
	.cfi_offset w23, -56
	.cfi_offset w24, -64
Lloh19:
	adrp	x0, l_.str.1@PAGE
Lloh20:
	add	x0, x0, l_.str.1@PAGEOFF
Lloh21:
	adrp	x1, l_.str.2@PAGE
Lloh22:
	add	x1, x1, l_.str.2@PAGEOFF
	bl	_fopen
	cbz	x0, LBB1_5
; %bb.1:
	mov	x19, x0
	adrp	x21, _num_bars@PAGE
	ldr	w8, [x21, _num_bars@PAGEOFF]
	cmp	w8, #1
	b.lt	LBB1_4
; %bb.2:
	mov	x22, #0                         ; =0x0
Lloh23:
	adrp	x8, _bars@GOTPAGE
Lloh24:
	ldr	x8, [x8, _bars@GOTPAGEOFF]
	add	x23, x8, #24
Lloh25:
	adrp	x20, l_.str.3@PAGE
Lloh26:
	add	x20, x20, l_.str.3@PAGEOFF
LBB1_3:                                 ; =>This Inner Loop Header: Depth=1
	ldur	x8, [x23, #-24]
	ldur	q0, [x23, #-16]
	ldp	d1, d2, [x23]
	ldr	w9, [x23, #16]
	str	x9, [sp, #40]
	stp	d1, d2, [sp, #24]
	stur	q0, [sp, #8]
	str	x8, [sp]
	mov	x0, x19
	mov	x1, x20
	bl	_fprintf
	add	x22, x22, #1
	ldrsw	x8, [x21, _num_bars@PAGEOFF]
	add	x23, x23, #48
	cmp	x22, x8
	b.lt	LBB1_3
LBB1_4:
	mov	x0, x19
	ldp	x29, x30, [sp, #96]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #80]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             ; 16-byte Folded Reload
	add	sp, sp, #112
	b	_fclose
LBB1_5:
	ldp	x29, x30, [sp, #96]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #80]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             ; 16-byte Folded Reload
	add	sp, sp, #112
	ret
	.loh AdrpAdd	Lloh21, Lloh22
	.loh AdrpAdd	Lloh19, Lloh20
	.loh AdrpAdd	Lloh25, Lloh26
	.loh AdrpLdrGot	Lloh23, Lloh24
	.cfi_endproc
                                        ; -- End function
	.globl	_update_ohlc                    ; -- Begin function update_ohlc
	.p2align	2
_update_ohlc:                           ; @update_ohlc
	.cfi_startproc
; %bb.0:
	stp	d9, d8, [sp, #-64]!             ; 16-byte Folded Spill
	stp	x22, x21, [sp, #16]             ; 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             ; 16-byte Folded Spill
	stp	x29, x30, [sp, #48]             ; 16-byte Folded Spill
	add	x29, sp, #48
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	.cfi_offset w21, -40
	.cfi_offset w22, -48
	.cfi_offset b8, -56
	.cfi_offset b9, -64
	mov	x8, #13531                      ; =0x34db
	movk	x8, #55222, lsl #16
	movk	x8, #56962, lsl #32
	movk	x8, #17179, lsl #48
	smulh	x8, x0, x8
	asr	x9, x8, #18
	add	x20, x9, x8, lsr #63
	adrp	x19, _ohlc_trades@PAGE
	ldr	w8, [x19, _ohlc_trades@PAGEOFF]
	adrp	x21, _ohlc_second@PAGE
	ldr	x9, [x21, _ohlc_second@PAGEOFF]
	cmp	w8, #1
	ccmp	x20, x9, #0, ge
	b.eq	LBB2_4
; %bb.1:
	adrp	x22, _ohlc_open@PAGE
	cmp	w8, #1
	b.lt	LBB2_10
; %bb.2:
	adrp	x10, _num_bars@PAGE
	ldrsw	x11, [x10, _num_bars@PAGEOFF]
	mov	w12, #24464                     ; =0x5f90
	movk	w12, #1, lsl #16
	cmp	w11, w12
	b.lt	LBB2_9
; %bb.3:
Lloh27:
	adrp	x8, ___stderrp@GOTPAGE
Lloh28:
	ldr	x8, [x8, ___stderrp@GOTPAGEOFF]
Lloh29:
	ldr	x3, [x8]
Lloh30:
	adrp	x0, l_.str@PAGE
Lloh31:
	add	x0, x0, l_.str@PAGEOFF
	mov	w1, #38                         ; =0x26
	mov	w2, #1                          ; =0x1
	mov.16b	v8, v0
	bl	_fwrite
	mov.16b	v0, v8
	b	LBB2_10
LBB2_4:
	adrp	x9, _ohlc_high@PAGE
	ldr	d1, [x9, _ohlc_high@PAGEOFF]
	fcmp	d0, d1
	b.le	LBB2_6
; %bb.5:
	str	d0, [x9, _ohlc_high@PAGEOFF]
LBB2_6:
	adrp	x9, _ohlc_low@PAGE
	ldr	d1, [x9, _ohlc_low@PAGEOFF]
	fcmp	d0, d1
	b.pl	LBB2_8
; %bb.7:
	str	d0, [x9, _ohlc_low@PAGEOFF]
LBB2_8:
	adrp	x9, _ohlc_close@PAGE
	str	d0, [x9, _ohlc_close@PAGEOFF]
	add	w8, w8, #1
	str	w8, [x19, _ohlc_trades@PAGEOFF]
	ldp	x29, x30, [sp, #48]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #32]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             ; 16-byte Folded Reload
	ldp	d9, d8, [sp], #64               ; 16-byte Folded Reload
	ret
LBB2_9:
	mov	w12, #48                        ; =0x30
Lloh32:
	adrp	x13, _bars@GOTPAGE
Lloh33:
	ldr	x13, [x13, _bars@GOTPAGEOFF]
	ldr	d1, [x22, _ohlc_open@PAGEOFF]
Lloh34:
	adrp	x14, _ohlc_high@PAGE
Lloh35:
	add	x14, x14, _ohlc_high@PAGEOFF
	ld1.d	{ v1 }[1], [x14]
Lloh36:
	adrp	x14, _ohlc_low@PAGE
Lloh37:
	ldr	d2, [x14, _ohlc_low@PAGEOFF]
Lloh38:
	adrp	x14, _ohlc_close@PAGE
Lloh39:
	add	x14, x14, _ohlc_close@PAGEOFF
	ld1.d	{ v2 }[1], [x14]
	smaddl	x12, w11, w12, x13
	str	x9, [x12]
	stur	q2, [x12, #24]
	stur	q1, [x12, #8]
	str	w8, [x12, #40]
	add	w8, w11, #1
	str	w8, [x10, _num_bars@PAGEOFF]
LBB2_10:
	str	x20, [x21, _ohlc_second@PAGEOFF]
Lloh40:
	adrp	x8, _ohlc_close@PAGE
	str	d0, [x8, _ohlc_close@PAGEOFF]
Lloh41:
	adrp	x8, _ohlc_low@PAGE
	str	d0, [x8, _ohlc_low@PAGEOFF]
Lloh42:
	adrp	x8, _ohlc_high@PAGE
	str	d0, [x8, _ohlc_high@PAGEOFF]
	mov	w8, #1                          ; =0x1
	str	d0, [x22, _ohlc_open@PAGEOFF]
	str	w8, [x19, _ohlc_trades@PAGEOFF]
	ldp	x29, x30, [sp, #48]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #32]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             ; 16-byte Folded Reload
	ldp	d9, d8, [sp], #64               ; 16-byte Folded Reload
	ret
	.loh AdrpAdd	Lloh30, Lloh31
	.loh AdrpLdrGotLdr	Lloh27, Lloh28, Lloh29
	.loh AdrpAdd	Lloh38, Lloh39
	.loh AdrpAdrp	Lloh36, Lloh38
	.loh AdrpLdr	Lloh36, Lloh37
	.loh AdrpAdd	Lloh34, Lloh35
	.loh AdrpLdrGot	Lloh32, Lloh33
	.loh AdrpAdrp	Lloh41, Lloh42
	.loh AdrpAdrp	Lloh40, Lloh41
	.cfi_endproc
                                        ; -- End function
	.globl	_print_all_ohlc                 ; -- Begin function print_all_ohlc
	.p2align	2
_print_all_ohlc:                        ; @print_all_ohlc
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #96
	stp	x22, x21, [sp, #48]             ; 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             ; 16-byte Folded Spill
	stp	x29, x30, [sp, #80]             ; 16-byte Folded Spill
	add	x29, sp, #80
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	.cfi_offset w21, -40
	.cfi_offset w22, -48
Lloh43:
	adrp	x0, l_str@PAGE
Lloh44:
	add	x0, x0, l_str@PAGEOFF
	bl	_puts
Lloh45:
	adrp	x8, l_.str.11@PAGE
Lloh46:
	add	x8, x8, l_.str.11@PAGEOFF
Lloh47:
	adrp	x9, l_.str.10@PAGE
Lloh48:
	add	x9, x9, l_.str.10@PAGEOFF
Lloh49:
	adrp	x10, l_.str.9@PAGE
Lloh50:
	add	x10, x10, l_.str.9@PAGEOFF
Lloh51:
	adrp	x11, l_.str.8@PAGE
Lloh52:
	add	x11, x11, l_.str.8@PAGEOFF
	stp	x9, x8, [sp, #32]
Lloh53:
	adrp	x8, l_.str.7@PAGE
Lloh54:
	add	x8, x8, l_.str.7@PAGEOFF
Lloh55:
	adrp	x9, l_.str.6@PAGE
Lloh56:
	add	x9, x9, l_.str.6@PAGEOFF
	stp	x11, x10, [sp, #16]
	stp	x9, x8, [sp]
Lloh57:
	adrp	x0, l_.str.5@PAGE
Lloh58:
	add	x0, x0, l_.str.5@PAGEOFF
	bl	_printf
	adrp	x20, _num_bars@PAGE
	ldr	w8, [x20, _num_bars@PAGEOFF]
	cmp	w8, #1
	b.lt	LBB3_3
; %bb.1:
	mov	x21, #0                         ; =0x0
Lloh59:
	adrp	x8, _bars@GOTPAGE
Lloh60:
	ldr	x8, [x8, _bars@GOTPAGEOFF]
	add	x22, x8, #24
Lloh61:
	adrp	x19, l_.str.12@PAGE
Lloh62:
	add	x19, x19, l_.str.12@PAGEOFF
LBB3_2:                                 ; =>This Inner Loop Header: Depth=1
	ldur	x8, [x22, #-24]
	ldur	q0, [x22, #-16]
	ldp	d1, d2, [x22]
	ldr	w9, [x22, #16]
	str	x9, [sp, #40]
	stp	d1, d2, [sp, #24]
	stur	q0, [sp, #8]
	str	x8, [sp]
	mov	x0, x19
	bl	_printf
	add	x21, x21, #1
	ldrsw	x8, [x20, _num_bars@PAGEOFF]
	add	x22, x22, #48
	cmp	x21, x8
	b.lt	LBB3_2
LBB3_3:
	ldp	x29, x30, [sp, #80]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #64]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             ; 16-byte Folded Reload
	add	sp, sp, #96
	ret
	.loh AdrpAdd	Lloh57, Lloh58
	.loh AdrpAdd	Lloh55, Lloh56
	.loh AdrpAdd	Lloh53, Lloh54
	.loh AdrpAdd	Lloh51, Lloh52
	.loh AdrpAdd	Lloh49, Lloh50
	.loh AdrpAdd	Lloh47, Lloh48
	.loh AdrpAdd	Lloh45, Lloh46
	.loh AdrpAdd	Lloh43, Lloh44
	.loh AdrpAdd	Lloh61, Lloh62
	.loh AdrpLdrGot	Lloh59, Lloh60
	.cfi_endproc
                                        ; -- End function
	.globl	_signal_check                   ; -- Begin function signal_check
	.p2align	2
_signal_check:                          ; @signal_check
	.cfi_startproc
; %bb.0:
	fsub	d2, d0, d1
	fabd	d0, d0, d1
	mov	x8, #60813                      ; =0xed8d
	movk	x8, #41141, lsl #16
	movk	x8, #50935, lsl #32
	movk	x8, #16048, lsl #48
	fmov	d1, x8
	fcmp	d0, d1
	movi.2d	v0, #0000000000000000
	fcsel	d0, d0, d2, mi
	adrp	x8, _has_prev_d@PAGE
	ldr	w10, [x8, _has_prev_d@PAGEOFF]
	adrp	x9, _prev_d@PAGE
	cbz	w10, LBB4_8
; %bb.1:
	ldr	d1, [x9, _prev_d@PAGEOFF]
	fcmp	d0, #0.0
	b.le	LBB4_4
; %bb.2:
	fcmp	d1, #0.0
	b.hi	LBB4_4
; %bb.3:
	mov	w10, #1                         ; =0x1
Lloh63:
	adrp	x11, _buy_count@PAGE
Lloh64:
	add	x11, x11, _buy_count@PAGEOFF
	b	LBB4_7
LBB4_4:
	fcmp	d0, #0.0
	b.pl	LBB4_8
; %bb.5:
	fcmp	d1, #0.0
	b.lt	LBB4_8
; %bb.6:
	mov	w10, #-1                        ; =0xffffffff
Lloh65:
	adrp	x11, _sell_count@PAGE
Lloh66:
	add	x11, x11, _sell_count@PAGEOFF
LBB4_7:
	ldr	w12, [x11]
	add	w12, w12, #1
	str	w12, [x11]
	str	w10, [x0]
LBB4_8:
	str	d0, [x9, _prev_d@PAGEOFF]
	mov	w9, #1                          ; =0x1
	str	w9, [x8, _has_prev_d@PAGEOFF]
	ret
	.loh AdrpAdd	Lloh63, Lloh64
	.loh AdrpAdd	Lloh65, Lloh66
	.cfi_endproc
                                        ; -- End function
	.globl	_vwap                           ; -- Begin function vwap
	.p2align	2
_vwap:                                  ; @vwap
	.cfi_startproc
; %bb.0:
	ldr	d2, [x0]
	fmadd	d0, d0, d1, d2
	str	d0, [x0]
	ldr	d0, [x1]
	fadd	d0, d1, d0
	str	d0, [x1]
	ldr	d1, [x0]
	fdiv	d0, d1, d0
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	_update_sma_running             ; -- Begin function update_sma_running
	.p2align	2
_update_sma_running:                    ; @update_sma_running
	.cfi_startproc
; %bb.0:
	sdiv	w8, w0, w3
	msub	w8, w8, w3, w0
	ldr	d1, [x1, w8, sxtw #3]
	ldr	d2, [x2]
	fsub	d1, d2, d1
	str	d1, [x2]
	str	d0, [x1, w8, sxtw #3]
	ldr	d1, [x2]
	fadd	d0, d0, d1
	str	d0, [x2]
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	_update_sma_static              ; -- Begin function update_sma_static
	.p2align	2
_update_sma_static:                     ; @update_sma_static
	.cfi_startproc
; %bb.0:
	sdiv	w8, w0, w3
	msub	w8, w8, w3, w0
	str	d0, [x1, w8, sxtw #3]
	str	xzr, [x2]
	cmp	w3, #1
	b.lt	LBB7_7
; %bb.1:
	mov	w8, w3
	movi.2d	v0, #0000000000000000
	cmp	w3, #8
	b.lo	LBB7_4
; %bb.2:
	add	x9, x1, x8, lsl #3
	cmp	x2, x9
	b.hs	LBB7_8
; %bb.3:
	add	x9, x2, #8
	cmp	x1, x9
	b.hs	LBB7_8
LBB7_4:
	mov	x9, #0                          ; =0x0
LBB7_5:
	add	x10, x1, x9, lsl #3
	sub	x8, x8, x9
LBB7_6:                                 ; =>This Inner Loop Header: Depth=1
	ldr	d1, [x10], #8
	fadd	d0, d1, d0
	str	d0, [x2]
	subs	x8, x8, #1
	b.ne	LBB7_6
LBB7_7:
	ret
LBB7_8:
	and	x9, x8, #0x7ffffff8
	add	x10, x1, #32
	mov	x11, x9
LBB7_9:                                 ; =>This Inner Loop Header: Depth=1
	ldp	q1, q2, [x10, #-32]
	mov	d3, v1[1]
	mov	d4, v2[1]
	ldp	q5, q6, [x10], #64
	mov	d7, v5[1]
	mov	d16, v6[1]
	fadd	d0, d0, d1
	fadd	d0, d0, d3
	fadd	d0, d0, d2
	fadd	d0, d0, d4
	fadd	d0, d0, d5
	fadd	d0, d0, d7
	fadd	d0, d0, d6
	fadd	d0, d0, d16
	subs	x11, x11, #8
	b.ne	LBB7_9
; %bb.10:
	str	d0, [x2]
	cmp	x9, x8
	b.eq	LBB7_7
	b	LBB7_5
	.cfi_endproc
                                        ; -- End function
	.globl	_num_bars                       ; @num_bars
.zerofill __DATA,__common,_num_bars,4,2
	.globl	_ohlc_trades                    ; @ohlc_trades
.zerofill __DATA,__common,_ohlc_trades,4,2
	.section	__DATA,__data
	.globl	_ohlc_second                    ; @ohlc_second
	.p2align	3, 0x0
_ohlc_second:
	.quad	-1                              ; 0xffffffffffffffff

	.globl	_ohlc_open                      ; @ohlc_open
.zerofill __DATA,__common,_ohlc_open,8,3
	.globl	_ohlc_high                      ; @ohlc_high
.zerofill __DATA,__common,_ohlc_high,8,3
	.globl	_ohlc_low                       ; @ohlc_low
.zerofill __DATA,__common,_ohlc_low,8,3
	.globl	_ohlc_close                     ; @ohlc_close
.zerofill __DATA,__common,_ohlc_close,8,3
	.globl	_above                          ; @above
.zerofill __DATA,__common,_above,4,2
	.globl	_prev_above                     ; @prev_above
.zerofill __DATA,__common,_prev_above,4,2
	.globl	_has_prev_d                     ; @has_prev_d
.zerofill __DATA,__common,_has_prev_d,4,2
	.globl	_buy_count                      ; @buy_count
.zerofill __DATA,__common,_buy_count,4,2
	.globl	_sell_count                     ; @sell_count
.zerofill __DATA,__common,_sell_count,4,2
	.section	__TEXT,__cstring,cstring_literals
l_.str:                                 ; @.str
	.asciz	"Too many OHLC bars, dropping the rest\n"

	.comm	_bars,4320000,3                 ; @bars
l_.str.1:                               ; @.str.1
	.asciz	"./files/ohlc.txt"

l_.str.2:                               ; @.str.2
	.asciz	"w"

l_.str.3:                               ; @.str.3
	.asciz	"%lld %.8f %.8f %.8f %.8f %d\n"

l_.str.5:                               ; @.str.5
	.asciz	"%-12s %-15s %-15s %-15s %-15s %s\n"

l_.str.6:                               ; @.str.6
	.asciz	"second"

l_.str.7:                               ; @.str.7
	.asciz	"open"

l_.str.8:                               ; @.str.8
	.asciz	"high"

l_.str.9:                               ; @.str.9
	.asciz	"low"

l_.str.10:                              ; @.str.10
	.asciz	"close"

l_.str.11:                              ; @.str.11
	.asciz	"trades"

l_.str.12:                              ; @.str.12
	.asciz	"%-12lld %-15.8f %-15.8f %-15.8f %-15.8f %d\n"

.zerofill __DATA,__bss,_prev_d,8,3      ; @prev_d
l_str:                                  ; @str
	.asciz	"\nOne-second OHLC bars (second = time / 1,000,000)"

.subsections_via_symbols
