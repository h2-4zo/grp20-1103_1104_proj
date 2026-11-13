	.build_version macos, 26, 0	sdk_version 27, 2
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_read_trades                    ; -- Begin function read_trades
	.p2align	2
_read_trades:                           ; @read_trades
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #304
	stp	x20, x19, [sp, #272]            ; 16-byte Folded Spill
	stp	x29, x30, [sp, #288]            ; 16-byte Folded Spill
	add	x29, sp, #288
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	mov	x19, x1
	mov	x2, x0
Lloh0:
	adrp	x8, ___stack_chk_guard@GOTPAGE
Lloh1:
	ldr	x8, [x8, ___stack_chk_guard@GOTPAGEOFF]
Lloh2:
	ldr	x8, [x8]
	stur	x8, [x29, #-24]
	add	x0, sp, #8
	mov	w1, #256                        ; =0x100
	bl	_fgets
	cbz	x0, LBB0_40
; %bb.1:
	add	x10, sp, #8
	mov	w8, #1                          ; =0x1
	mov	w9, #10                         ; =0xa
	mov	w11, #100                       ; =0x64
Lloh3:
	adrp	x12, _my_atof.pow10_tab@PAGE
Lloh4:
	add	x12, x12, _my_atof.pow10_tab@PAGEOFF
LBB0_2:                                 ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB0_4 Depth 2
                                        ;     Child Loop BB0_8 Depth 2
                                        ;     Child Loop BB0_26 Depth 2
                                        ;     Child Loop BB0_20 Depth 2
                                        ;     Child Loop BB0_29 Depth 2
	mov	x13, x10
	b	LBB0_4
LBB0_3:                                 ;   in Loop: Header=BB0_4 Depth=2
	add	x13, x13, #1
LBB0_4:                                 ;   Parent Loop BB0_2 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	add	x10, x10, #1
	ldrb	w14, [x13]
	cmp	w14, #10
	b.eq	LBB0_3
; %bb.5:                                ;   in Loop: Header=BB0_4 Depth=2
	cmp	w14, #44
	b.eq	LBB0_3
; %bb.6:                                ;   in Loop: Header=BB0_2 Depth=1
	cbz	w14, LBB0_39
; %bb.7:                                ;   in Loop: Header=BB0_2 Depth=1
	ands	w14, w14, #0xff
	b.eq	LBB0_11
LBB0_8:                                 ;   Parent Loop BB0_2 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	cmp	w14, #10
	b.eq	LBB0_15
; %bb.9:                                ;   in Loop: Header=BB0_8 Depth=2
	cmp	w14, #44
	b.eq	LBB0_15
; %bb.10:                               ;   in Loop: Header=BB0_8 Depth=2
	ldrb	w14, [x10], #1
	ands	w14, w14, #0xff
	b.ne	LBB0_8
LBB0_11:                                ;   in Loop: Header=BB0_2 Depth=1
	mov	x10, #0                         ; =0x0
	cmp	w8, #4
	b.le	LBB0_16
LBB0_12:                                ;   in Loop: Header=BB0_2 Depth=1
	cmp	w8, #5
	b.eq	LBB0_24
; %bb.13:                               ;   in Loop: Header=BB0_2 Depth=1
	cmp	w8, #6
	b.ne	LBB0_33
; %bb.14:                               ;   in Loop: Header=BB0_2 Depth=1
	ldrb	w13, [x13]
	and	w13, w13, #0xffffffdf
	cmp	w13, #70
	cset	w13, eq
	str	w13, [x19, #24]
	add	w8, w8, #1
	cbnz	x10, LBB0_2
	b	LBB0_39
LBB0_15:                                ;   in Loop: Header=BB0_2 Depth=1
	sturb	wzr, [x10, #-1]
	cmp	w8, #4
	b.gt	LBB0_12
LBB0_16:                                ;   in Loop: Header=BB0_2 Depth=1
	cmp	w8, #2
	b.eq	LBB0_27
; %bb.17:                               ;   in Loop: Header=BB0_2 Depth=1
	cmp	w8, #3
	b.ne	LBB0_33
; %bb.18:                               ;   in Loop: Header=BB0_2 Depth=1
	mov	x15, #0                         ; =0x0
	mov	w14, #0                         ; =0x0
	mov	w16, #0                         ; =0x0
	b	LBB0_20
LBB0_19:                                ;   in Loop: Header=BB0_20 Depth=2
	mov	w16, #1                         ; =0x1
	add	x13, x13, #1
LBB0_20:                                ;   Parent Loop BB0_2 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldrb	w17, [x13]
	cmp	w17, #46
	b.eq	LBB0_19
; %bb.21:                               ;   in Loop: Header=BB0_20 Depth=2
	cbz	w17, LBB0_23
; %bb.22:                               ;   in Loop: Header=BB0_20 Depth=2
	sxtb	x17, w17
	madd	x15, x15, x9, x17
	sub	x15, x15, #48
	cmp	w16, #0
	cset	w16, ne
	cinc	w14, w14, ne
	add	x13, x13, #1
	b	LBB0_20
LBB0_23:                                ;   in Loop: Header=BB0_2 Depth=1
	scvtf	d0, x15
	ldr	d1, [x12, w14, sxtw #3]
	fdiv	d0, d0, d1
	str	d0, [x19, #16]
	add	w8, w8, #1
	cbnz	x10, LBB0_2
	b	LBB0_39
LBB0_24:                                ;   in Loop: Header=BB0_2 Depth=1
	ldrb	w14, [x13]
	sub	w15, w14, #48
	cmp	w15, #9
	b.hi	LBB0_31
; %bb.25:                               ;   in Loop: Header=BB0_2 Depth=1
	mov	x15, #0                         ; =0x0
	mov	w16, #1                         ; =0x1
LBB0_26:                                ;   Parent Loop BB0_2 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	mul	x15, x15, x9
	sub	w14, w14, #48
	add	x15, x15, w14, uxtb
	ldrb	w14, [x13, x16]
	sub	w17, w14, #48
	add	x16, x16, #1
	cmp	w17, #10
	b.lo	LBB0_26
	b	LBB0_32
LBB0_27:                                ;   in Loop: Header=BB0_2 Depth=1
	ldrb	w14, [x13]
	sub	w15, w14, #48
	cmp	w15, #9
	b.hi	LBB0_34
; %bb.28:                               ;   in Loop: Header=BB0_2 Depth=1
	mov	x15, #0                         ; =0x0
LBB0_29:                                ;   Parent Loop BB0_2 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	mul	x15, x15, x9
	sub	w14, w14, #48
	add	x15, x15, w14, uxtb
	ldrb	w14, [x13, #1]!
	sub	w16, w14, #48
	cmp	w16, #10
	b.lo	LBB0_29
; %bb.30:                               ;   in Loop: Header=BB0_2 Depth=1
	mul	x15, x15, x11
	cmp	w14, #46
	b.eq	LBB0_35
	b	LBB0_37
LBB0_31:                                ;   in Loop: Header=BB0_2 Depth=1
	mov	x15, #0                         ; =0x0
LBB0_32:                                ;   in Loop: Header=BB0_2 Depth=1
	str	x15, [x19]
LBB0_33:                                ;   in Loop: Header=BB0_2 Depth=1
	add	w8, w8, #1
	cbnz	x10, LBB0_2
	b	LBB0_39
LBB0_34:                                ;   in Loop: Header=BB0_2 Depth=1
	mov	x15, #0                         ; =0x0
	cmp	w14, #46
	b.ne	LBB0_37
LBB0_35:                                ;   in Loop: Header=BB0_2 Depth=1
	ldrb	w14, [x13, #1]
	sub	w14, w14, #48
	cmp	w14, #9
	b.hi	LBB0_37
; %bb.36:                               ;   in Loop: Header=BB0_2 Depth=1
	ldrb	w13, [x13, #2]
	sub	w13, w13, #48
	add	w14, w14, w14, lsl #2
	ubfiz	x14, x14, #1, #7
	cmp	w13, #9
	add	x13, x14, w13, uxtb
	csel	x13, x14, x13, hi
	b	LBB0_38
LBB0_37:                                ;   in Loop: Header=BB0_2 Depth=1
	mov	x13, #0                         ; =0x0
LBB0_38:                                ;   in Loop: Header=BB0_2 Depth=1
	add	x13, x13, x15
	str	x13, [x19, #8]
	add	w8, w8, #1
	cbnz	x10, LBB0_2
LBB0_39:
	mov	w0, #1                          ; =0x1
LBB0_40:
	ldur	x8, [x29, #-24]
Lloh5:
	adrp	x9, ___stack_chk_guard@GOTPAGE
Lloh6:
	ldr	x9, [x9, ___stack_chk_guard@GOTPAGEOFF]
Lloh7:
	ldr	x9, [x9]
	cmp	x9, x8
	b.ne	LBB0_42
; %bb.41:
	ldp	x29, x30, [sp, #288]            ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #272]            ; 16-byte Folded Reload
	add	sp, sp, #304
	ret
LBB0_42:
	bl	___stack_chk_fail
	.loh AdrpLdrGotLdr	Lloh0, Lloh1, Lloh2
	.loh AdrpAdd	Lloh3, Lloh4
	.loh AdrpLdrGotLdr	Lloh5, Lloh6, Lloh7
	.cfi_endproc
                                        ; -- End function
	.globl	_main                           ; -- Begin function main
	.p2align	2
_main:                                  ; @main
	.cfi_startproc
; %bb.0:
	stp	d11, d10, [sp, #-128]!          ; 16-byte Folded Spill
	stp	d9, d8, [sp, #16]               ; 16-byte Folded Spill
	stp	x28, x27, [sp, #32]             ; 16-byte Folded Spill
	stp	x26, x25, [sp, #48]             ; 16-byte Folded Spill
	stp	x24, x23, [sp, #64]             ; 16-byte Folded Spill
	stp	x22, x21, [sp, #80]             ; 16-byte Folded Spill
	stp	x20, x19, [sp, #96]             ; 16-byte Folded Spill
	stp	x29, x30, [sp, #112]            ; 16-byte Folded Spill
	add	x29, sp, #112
	sub	sp, sp, #2240
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	.cfi_offset w21, -40
	.cfi_offset w22, -48
	.cfi_offset w23, -56
	.cfi_offset w24, -64
	.cfi_offset w25, -72
	.cfi_offset w26, -80
	.cfi_offset w27, -88
	.cfi_offset w28, -96
	.cfi_offset b8, -104
	.cfi_offset b9, -112
	.cfi_offset b10, -120
	.cfi_offset b11, -128
Lloh8:
	adrp	x8, ___stack_chk_guard@GOTPAGE
Lloh9:
	ldr	x8, [x8, ___stack_chk_guard@GOTPAGEOFF]
Lloh10:
	ldr	x8, [x8]
	stur	x8, [x29, #-128]
Lloh11:
	adrp	x0, l_.str@PAGE
Lloh12:
	add	x0, x0, l_.str@PAGEOFF
Lloh13:
	adrp	x1, l_.str.1@PAGE
Lloh14:
	add	x1, x1, l_.str.1@PAGEOFF
	bl	_fopen
	cbz	x0, LBB1_33
; %bb.1:
	mov	x20, x0
	mov	x19, #-1                        ; =0xffffffffffffffff
LBB1_2:                                 ; =>This Inner Loop Header: Depth=1
	add	x0, sp, #1968
	mov	w1, #256                        ; =0x100
	mov	x2, x20
	bl	_fgets
	add	x19, x19, #1
	cbnz	x0, LBB1_2
; %bb.3:
	mov	x0, x20
	bl	_rewind
	mov	x0, x19
	mov	w1, #32                         ; =0x20
	bl	_calloc
	adrp	x21, _trades@PAGE
	str	x0, [x21, _trades@PAGEOFF]
	cbz	x0, LBB1_34
; %bb.4:
	stp	xzr, xzr, [sp, #48]
	stp	xzr, xzr, [sp, #32]
	str	xzr, [sp, #1952]
	movi.2d	v0, #0000000000000000
	str	q0, [sp, #1936]
	str	q0, [sp, #1920]
	str	q0, [sp, #1904]
	str	q0, [sp, #1888]
	str	q0, [sp, #1872]
	str	q0, [sp, #1856]
	str	q0, [sp, #1840]
	str	q0, [sp, #1824]
	str	q0, [sp, #1808]
	str	q0, [sp, #1792]
	str	q0, [sp, #1776]
	str	q0, [sp, #1760]
	str	q0, [sp, #1744]
	str	q0, [sp, #1728]
	str	q0, [sp, #1712]
	str	q0, [sp, #1696]
	str	q0, [sp, #1680]
	add	x0, sp, #80
	mov	w1, #1600                       ; =0x640
	bl	_bzero
	mov	x23, #0                         ; =0x0
	mov	x22, #0                         ; =0x0
	mov	w24, #24576                     ; =0x6000
	movk	w24, #5859, lsl #16
LBB1_5:                                 ; =>This Inner Loop Header: Depth=1
	ldr	x8, [x21, _trades@PAGEOFF]
	add	x1, x8, x23
	mov	x0, x20
	bl	_read_trades
	cbz	w0, LBB1_8
; %bb.6:                                ;   in Loop: Header=BB1_5 Depth=1
	add	x22, x22, #1
	add	x23, x23, #32
	cmp	x23, x24
	b.ne	LBB1_5
; %bb.7:
	mov	w22, #6912                      ; =0x1b00
	movk	w22, #183, lsl #16
LBB1_8:
	mov	x0, x20
	bl	_fclose
	add	x1, sp, #64
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x9, x8, [sp, #64]
	stp	x9, x8, [sp, #16]               ; 16-byte Folded Spill
	cbz	x22, LBB1_22
; %bb.9:
	mov	x25, #0                         ; =0x0
	mov	x20, #0                         ; =0x0
	mov	w24, #0                         ; =0x0
	mov	x23, #0                         ; =0x0
	movi.2d	v9, #0000000000000000
	mov	x8, #4636737291354636288        ; =0x4059000000000000
	fmov	d10, x8
	mov	w26, #200                       ; =0xc8
	mov	x27, #-35                       ; =0xffffffffffffffdd
Lloh15:
	adrp	x28, _buy_count@GOTPAGE
Lloh16:
	ldr	x28, [x28, _buy_count@GOTPAGEOFF]
	b	LBB1_13
LBB1_10:                                ;   in Loop: Header=BB1_13 Depth=1
	mov	w9, #0                          ; =0x0
LBB1_11:                                ;   in Loop: Header=BB1_13 Depth=1
	ldr	x10, [x21, _trades@PAGEOFF]
	add	x10, x10, x25
	str	w9, [x10, #28]
	mov	w24, #1                         ; =0x1
	mov	x23, x8
LBB1_12:                                ;   in Loop: Header=BB1_13 Depth=1
	fadd	d9, d9, d8
	add	x20, x20, #1
	add	x25, x25, #32
	cmp	x22, x20
	b.eq	LBB1_23
LBB1_13:                                ; =>This Inner Loop Header: Depth=1
	ldr	x8, [x21, _trades@PAGEOFF]
	add	x8, x8, x25
	ldp	d0, d1, [x8, #8]
	scvtf	d0, d0
	fdiv	d0, d0, d10
	add	x0, sp, #56
	add	x1, sp, #48
	bl	_vwap
	mov.16b	v8, v0
	ldr	x8, [x21, _trades@PAGEOFF]
	add	x8, x8, x25
	ldr	d0, [x8, #8]
	scvtf	d0, d0
	fdiv	d0, d0, d10
	ldr	x0, [x8]
	bl	_update_ohlc
	ldr	x8, [x21, _trades@PAGEOFF]
	add	x8, x8, x25
	ldr	x0, [x8, #8]
	add	x2, sp, #1680
	add	x3, sp, #40
	mov	x1, x20
	mov	w4, #35                         ; =0x23
	bl	_update_sma_running
	ldr	x8, [x21, _trades@PAGEOFF]
	add	x8, x8, x25
	ldr	x0, [x8, #8]
	add	x2, sp, #80
	add	x3, sp, #32
	mov	x1, x20
	mov	w4, #200                        ; =0xc8
	bl	_update_sma_running
	cmp	x20, #199
	b.lo	LBB1_12
; %bb.14:                               ;   in Loop: Header=BB1_13 Depth=1
	ldp	x9, x8, [sp, #32]
	mul	x8, x8, x26
	madd	x8, x9, x27, x8
	cbz	w24, LBB1_10
; %bb.15:                               ;   in Loop: Header=BB1_13 Depth=1
	cmp	x23, #0
	b.gt	LBB1_18
; %bb.16:                               ;   in Loop: Header=BB1_13 Depth=1
	cmp	x8, #0
	b.le	LBB1_18
; %bb.17:                               ;   in Loop: Header=BB1_13 Depth=1
	mov	w9, #1                          ; =0x1
	mov	x10, x28
	b	LBB1_21
LBB1_18:                                ;   in Loop: Header=BB1_13 Depth=1
	mov	w9, #0                          ; =0x0
	tbnz	x23, #63, LBB1_11
; %bb.19:                               ;   in Loop: Header=BB1_13 Depth=1
	tbz	x8, #63, LBB1_11
; %bb.20:                               ;   in Loop: Header=BB1_13 Depth=1
	mov	w9, #-1                         ; =0xffffffff
Lloh17:
	adrp	x10, _sell_count@GOTPAGE
Lloh18:
	ldr	x10, [x10, _sell_count@GOTPAGEOFF]
LBB1_21:                                ;   in Loop: Header=BB1_13 Depth=1
	ldr	w11, [x10]
	add	w11, w11, #1
	str	w11, [x10]
	b	LBB1_11
LBB1_22:
	movi.2d	v9, #0000000000000000
LBB1_23:
	add	x1, sp, #64
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x24, x23, [sp, #64]
Lloh19:
	adrp	x8, _ohlc_trades@GOTPAGE
Lloh20:
	ldr	x8, [x8, _ohlc_trades@GOTPAGEOFF]
Lloh21:
	ldr	w8, [x8]
	cmp	w8, #0
	b.le	LBB1_25
; %bb.24:
	bl	_save_ohlc_bar
LBB1_25:
Lloh22:
	adrp	x20, _num_bars@GOTPAGE
Lloh23:
	ldr	x20, [x20, _num_bars@GOTPAGEOFF]
	ldr	w8, [x20]
	movi.2d	v0, #0000000000000000
	movi.2d	v8, #0000000000000000
	cmp	w8, #1
	b.lt	LBB1_28
; %bb.26:
Lloh24:
	adrp	x9, _bars@GOTPAGE
Lloh25:
	ldr	x9, [x9, _bars@GOTPAGEOFF]
	add	x9, x9, #32
LBB1_27:                                ; =>This Inner Loop Header: Depth=1
	ldp	d1, d2, [x9, #-24]
	fadd	d1, d8, d1
	fadd	d1, d1, d2
	ldp	d2, d3, [x9, #-8]
	fadd	d1, d1, d2
	fadd	d8, d1, d3
	add	x9, x9, #48
	subs	x8, x8, #1
	b.ne	LBB1_27
LBB1_28:
Lloh26:
	adrp	x26, _buy_count@GOTPAGE
Lloh27:
	ldr	x26, [x26, _buy_count@GOTPAGEOFF]
Lloh28:
	adrp	x25, _sell_count@GOTPAGE
Lloh29:
	ldr	x25, [x25, _sell_count@GOTPAGEOFF]
	ldp	x8, x10, [sp, #16]              ; 16-byte Folded Reload
	sub	x8, x24, x8
	mov	w9, #51712                      ; =0xca00
	movk	w9, #15258, lsl #16
	sub	x10, x23, x10
	madd	x8, x8, x9, x10
	ucvtf	d1, x8
	mov	x8, #145685290680320            ; =0x848000000000
	movk	x8, #16686, lsl #48
	fmov	d2, x8
	fdiv	d11, d1, d2
	ucvtf	d2, x22
	fdiv	d1, d1, d2
	cmp	x22, #0
	fcsel	d10, d0, d1, eq
Lloh30:
	adrp	x0, l_str@PAGE
Lloh31:
	add	x0, x0, l_str@PAGEOFF
	bl	_puts
	str	x22, [sp]
Lloh32:
	adrp	x0, l_.str.4@PAGE
Lloh33:
	add	x0, x0, l_.str.4@PAGEOFF
	bl	_printf
Lloh34:
	ldr	w8, [x26]
	str	x8, [sp]
Lloh35:
	adrp	x0, l_.str.5@PAGE
Lloh36:
	add	x0, x0, l_.str.5@PAGEOFF
	bl	_printf
Lloh37:
	ldr	w8, [x25]
	str	x8, [sp]
Lloh38:
	adrp	x0, l_.str.6@PAGE
Lloh39:
	add	x0, x0, l_.str.6@PAGEOFF
	bl	_printf
	ldr	d1, [sp, #48]
	movi.2d	v0, #0000000000000000
	fcmp	d1, #0.0
	b.le	LBB1_30
; %bb.29:
	ldr	d0, [sp, #56]
	fdiv	d0, d0, d1
LBB1_30:
	str	d0, [sp]
Lloh40:
	adrp	x0, l_.str.7@PAGE
Lloh41:
	add	x0, x0, l_.str.7@PAGEOFF
	bl	_printf
	str	d9, [sp]
Lloh42:
	adrp	x0, l_.str.8@PAGE
Lloh43:
	add	x0, x0, l_.str.8@PAGEOFF
	bl	_printf
	ldr	w8, [x20]
	str	x8, [sp]
Lloh44:
	adrp	x0, l_.str.9@PAGE
Lloh45:
	add	x0, x0, l_.str.9@PAGEOFF
	bl	_printf
	str	d8, [sp]
Lloh46:
	adrp	x0, l_.str.10@PAGE
Lloh47:
	add	x0, x0, l_.str.10@PAGEOFF
	bl	_printf
	str	d11, [sp]
Lloh48:
	adrp	x0, l_.str.11@PAGE
Lloh49:
	add	x0, x0, l_.str.11@PAGEOFF
	bl	_printf
	str	d10, [sp]
Lloh50:
	adrp	x0, l_.str.12@PAGE
Lloh51:
	add	x0, x0, l_.str.12@PAGEOFF
	bl	_printf
Lloh52:
	adrp	x0, l_str.17@PAGE
Lloh53:
	add	x0, x0, l_str.17@PAGEOFF
	bl	_puts
	mov	w8, #32                         ; =0x20
	str	x8, [sp]
Lloh54:
	adrp	x0, l_.str.14@PAGE
Lloh55:
	add	x0, x0, l_.str.14@PAGEOFF
	bl	_printf
	mov	x8, #250001456365568            ; =0xe36000000000
	movk	x8, #16502, lsl #48
	str	x8, [sp]
Lloh56:
	adrp	x0, l_.str.15@PAGE
Lloh57:
	add	x0, x0, l_.str.15@PAGEOFF
	bl	_printf
	ucvtf	d0, x19
	mov	x8, #4629700416936869888        ; =0x4040000000000000
	fmov	d1, x8
	fmul	d0, d0, d1
	mov	x8, #4517110426252607488        ; =0x3eb0000000000000
	fmov	d1, x8
	fmul	d0, d0, d1
	str	d0, [sp]
Lloh58:
	adrp	x0, l_.str.16@PAGE
Lloh59:
	add	x0, x0, l_.str.16@PAGEOFF
	bl	_printf
	ldr	x0, [x21, _trades@PAGEOFF]
	bl	_free
	mov	w0, #0                          ; =0x0
	str	xzr, [x21, _trades@PAGEOFF]
LBB1_31:
	ldur	x8, [x29, #-128]
Lloh60:
	adrp	x9, ___stack_chk_guard@GOTPAGE
Lloh61:
	ldr	x9, [x9, ___stack_chk_guard@GOTPAGEOFF]
Lloh62:
	ldr	x9, [x9]
	cmp	x9, x8
	b.ne	LBB1_36
; %bb.32:
	add	sp, sp, #2240
	ldp	x29, x30, [sp, #112]            ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #96]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             ; 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             ; 16-byte Folded Reload
	ldp	x28, x27, [sp, #32]             ; 16-byte Folded Reload
	ldp	d9, d8, [sp, #16]               ; 16-byte Folded Reload
	ldp	d11, d10, [sp], #128            ; 16-byte Folded Reload
	ret
LBB1_33:
Lloh63:
	adrp	x0, l_.str@PAGE
Lloh64:
	add	x0, x0, l_.str@PAGEOFF
	bl	_perror
	b	LBB1_35
LBB1_34:
Lloh65:
	adrp	x0, l_.str.2@PAGE
Lloh66:
	add	x0, x0, l_.str.2@PAGEOFF
	bl	_perror
	mov	x0, x20
	bl	_fclose
LBB1_35:
	mov	w0, #1                          ; =0x1
	b	LBB1_31
LBB1_36:
	bl	___stack_chk_fail
	.loh AdrpAdd	Lloh13, Lloh14
	.loh AdrpAdd	Lloh11, Lloh12
	.loh AdrpLdrGotLdr	Lloh8, Lloh9, Lloh10
	.loh AdrpLdrGot	Lloh15, Lloh16
	.loh AdrpLdrGot	Lloh17, Lloh18
	.loh AdrpLdrGotLdr	Lloh19, Lloh20, Lloh21
	.loh AdrpLdrGot	Lloh22, Lloh23
	.loh AdrpLdrGot	Lloh24, Lloh25
	.loh AdrpAdd	Lloh38, Lloh39
	.loh AdrpAdd	Lloh35, Lloh36
	.loh AdrpAdd	Lloh32, Lloh33
	.loh AdrpAdd	Lloh30, Lloh31
	.loh AdrpLdrGotLdr	Lloh28, Lloh29, Lloh37
	.loh AdrpLdrGotLdr	Lloh26, Lloh27, Lloh34
	.loh AdrpAdd	Lloh58, Lloh59
	.loh AdrpAdd	Lloh56, Lloh57
	.loh AdrpAdd	Lloh54, Lloh55
	.loh AdrpAdd	Lloh52, Lloh53
	.loh AdrpAdd	Lloh50, Lloh51
	.loh AdrpAdd	Lloh48, Lloh49
	.loh AdrpAdd	Lloh46, Lloh47
	.loh AdrpAdd	Lloh44, Lloh45
	.loh AdrpAdd	Lloh42, Lloh43
	.loh AdrpAdd	Lloh40, Lloh41
	.loh AdrpLdrGotLdr	Lloh60, Lloh61, Lloh62
	.loh AdrpAdd	Lloh63, Lloh64
	.loh AdrpAdd	Lloh65, Lloh66
	.cfi_endproc
                                        ; -- End function
	.globl	_trades                         ; @trades
.zerofill __DATA,__common,_trades,8,3
	.section	__TEXT,__cstring,cstring_literals
l_.str:                                 ; @.str
	.asciz	"../csv_files/stress_full.csv"

l_.str.1:                               ; @.str.1
	.asciz	"r"

l_.str.2:                               ; @.str.2
	.asciz	"calloc"

l_.str.4:                               ; @.str.4
	.asciz	"Processed Trades : %zu\n"

l_.str.5:                               ; @.str.5
	.asciz	"BUY Signals      : %d\n"

l_.str.6:                               ; @.str.6
	.asciz	"SELL Signals     : %d\n"

l_.str.7:                               ; @.str.7
	.asciz	"Final VWAP       : %.8f\n"

l_.str.8:                               ; @.str.8
	.asciz	"VWAP Checksum    : %.8f\n"

l_.str.9:                               ; @.str.9
	.asciz	"Total OHLC Bars  : %d\n"

l_.str.10:                              ; @.str.10
	.asciz	"OHLC Checksum    : %.8f\n"

l_.str.11:                              ; @.str.11
	.asciz	"Total Time       : %.4f ms\n"

l_.str.12:                              ; @.str.12
	.asciz	"Avg Time/Trade  : %.2f ns\n"

l_.str.14:                              ; @.str.14
	.asciz	"sizeof(Trade)         : %zu bytes\n"

l_.str.15:                              ; @.str.15
	.asciz	"Fixed array (MAX)     : %.2f MB\n"

l_.str.16:                              ; @.str.16
	.asciz	"malloc'd (n_lines)    : %.2f MB\n"

	.section	__TEXT,__const
	.p2align	3, 0x0                          ; @my_atof.pow10_tab
_my_atof.pow10_tab:
	.quad	0x3ff0000000000000              ; double 1
	.quad	0x4024000000000000              ; double 10
	.quad	0x4059000000000000              ; double 100
	.quad	0x408f400000000000              ; double 1000
	.quad	0x40c3880000000000              ; double 1.0E+4
	.quad	0x40f86a0000000000              ; double 1.0E+5
	.quad	0x412e848000000000              ; double 1.0E+6
	.quad	0x416312d000000000              ; double 1.0E+7
	.quad	0x4197d78400000000              ; double 1.0E+8
	.quad	0x41cdcd6500000000              ; double 1.0E+9

	.section	__TEXT,__cstring,cstring_literals
l_str:                                  ; @str
	.asciz	"=== Execution Results ==="

l_str.17:                               ; @str.17
	.asciz	"\n=== Memory Comparison ==="

.subsections_via_symbols
