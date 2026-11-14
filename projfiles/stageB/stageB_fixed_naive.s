	.build_version macos, 26, 0	sdk_version 27, 2
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_read_trade                     ; -- Begin function read_trade
	.p2align	2
_read_trade:                            ; @read_trade
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #368
	stp	x28, x27, [sp, #272]            ; 16-byte Folded Spill
	stp	x26, x25, [sp, #288]            ; 16-byte Folded Spill
	stp	x24, x23, [sp, #304]            ; 16-byte Folded Spill
	stp	x22, x21, [sp, #320]            ; 16-byte Folded Spill
	stp	x20, x19, [sp, #336]            ; 16-byte Folded Spill
	stp	x29, x30, [sp, #352]            ; 16-byte Folded Spill
	add	x29, sp, #352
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
	mov	x19, x4
	mov	x20, x3
	mov	x21, x2
	mov	x22, x1
	mov	x2, x0
Lloh0:
	adrp	x8, ___stack_chk_guard@GOTPAGE
Lloh1:
	ldr	x8, [x8, ___stack_chk_guard@GOTPAGEOFF]
Lloh2:
	ldr	x8, [x8]
	stur	x8, [x29, #-88]
	add	x0, sp, #8
	mov	w1, #256                        ; =0x100
	bl	_fgets
	cbz	x0, LBB0_28
; %bb.1:
Lloh3:
	adrp	x1, l_.str@PAGE
Lloh4:
	add	x1, x1, l_.str@PAGEOFF
	add	x0, sp, #8
	bl	_strtok
	cbz	x0, LBB0_27
; %bb.2:
	mov	w24, #1                         ; =0x1
Lloh5:
	adrp	x25, _my_atof.pow10_tab@PAGE
Lloh6:
	add	x25, x25, _my_atof.pow10_tab@PAGEOFF
	mov	w26, #10                        ; =0xa
Lloh7:
	adrp	x23, l_.str@PAGE
Lloh8:
	add	x23, x23, l_.str@PAGEOFF
	b	LBB0_5
LBB0_3:                                 ;   in Loop: Header=BB0_5 Depth=1
	scvtf	d0, x9
	ldr	d1, [x25, w8, sxtw #3]
	fdiv	d0, d0, d1
	str	d0, [x20]
LBB0_4:                                 ;   in Loop: Header=BB0_5 Depth=1
	add	w24, w24, #1
	mov	x0, #0                          ; =0x0
	mov	x1, x23
	bl	_strtok
	cbz	x0, LBB0_27
LBB0_5:                                 ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB0_23 Depth 2
                                        ;     Child Loop BB0_10 Depth 2
                                        ;     Child Loop BB0_18 Depth 2
	cmp	w24, #4
	b.gt	LBB0_13
; %bb.6:                                ;   in Loop: Header=BB0_5 Depth=1
	cmp	w24, #2
	b.eq	LBB0_16
; %bb.7:                                ;   in Loop: Header=BB0_5 Depth=1
	cmp	w24, #3
	b.ne	LBB0_4
; %bb.8:                                ;   in Loop: Header=BB0_5 Depth=1
	mov	x9, #0                          ; =0x0
	mov	w8, #0                          ; =0x0
	mov	w10, #0                         ; =0x0
	b	LBB0_10
LBB0_9:                                 ;   in Loop: Header=BB0_10 Depth=2
	mov	w10, #1                         ; =0x1
	add	x0, x0, #1
LBB0_10:                                ;   Parent Loop BB0_5 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldrb	w11, [x0]
	cmp	w11, #46
	b.eq	LBB0_9
; %bb.11:                               ;   in Loop: Header=BB0_10 Depth=2
	cbz	w11, LBB0_3
; %bb.12:                               ;   in Loop: Header=BB0_10 Depth=2
	sxtb	x11, w11
	madd	x9, x9, x26, x11
	sub	x9, x9, #48
	cmp	w10, #0
	cset	w10, ne
	cinc	w8, w8, ne
	add	x0, x0, #1
	b	LBB0_10
LBB0_13:                                ;   in Loop: Header=BB0_5 Depth=1
	cmp	w24, #5
	b.eq	LBB0_21
; %bb.14:                               ;   in Loop: Header=BB0_5 Depth=1
	cmp	w24, #6
	b.ne	LBB0_4
; %bb.15:                               ;   in Loop: Header=BB0_5 Depth=1
	ldrb	w8, [x0]
	and	w8, w8, #0xffffffdf
	cmp	w8, #70
	cset	w8, eq
	str	w8, [x19]
	b	LBB0_4
LBB0_16:                                ;   in Loop: Header=BB0_5 Depth=1
	mov	x9, #0                          ; =0x0
	mov	w8, #0                          ; =0x0
	mov	w10, #0                         ; =0x0
	b	LBB0_18
LBB0_17:                                ;   in Loop: Header=BB0_18 Depth=2
	mov	w10, #1                         ; =0x1
	add	x0, x0, #1
LBB0_18:                                ;   Parent Loop BB0_5 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldrb	w11, [x0]
	cmp	w11, #46
	b.eq	LBB0_17
; %bb.19:                               ;   in Loop: Header=BB0_18 Depth=2
	cbz	w11, LBB0_24
; %bb.20:                               ;   in Loop: Header=BB0_18 Depth=2
	sxtb	x11, w11
	madd	x9, x9, x26, x11
	sub	x9, x9, #48
	cmp	w10, #0
	cset	w10, ne
	cinc	w8, w8, ne
	add	x0, x0, #1
	b	LBB0_18
LBB0_21:                                ;   in Loop: Header=BB0_5 Depth=1
	ldrb	w9, [x0]
	sub	w8, w9, #48
	cmp	w8, #9
	b.hi	LBB0_25
; %bb.22:                               ;   in Loop: Header=BB0_5 Depth=1
	mov	x8, #0                          ; =0x0
	add	x10, x0, #1
LBB0_23:                                ;   Parent Loop BB0_5 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	mul	x8, x8, x26
	sub	w9, w9, #48
	add	x8, x8, w9, uxtb
	ldrb	w9, [x10], #1
	sub	w11, w9, #48
	cmp	w11, #10
	b.lo	LBB0_23
	b	LBB0_26
LBB0_24:                                ;   in Loop: Header=BB0_5 Depth=1
	scvtf	d0, x9
	ldr	d1, [x25, w8, sxtw #3]
	fdiv	d0, d0, d1
	str	d0, [x21]
	b	LBB0_4
LBB0_25:                                ;   in Loop: Header=BB0_5 Depth=1
	mov	x8, #0                          ; =0x0
LBB0_26:                                ;   in Loop: Header=BB0_5 Depth=1
	str	x8, [x22]
	b	LBB0_4
LBB0_27:
	mov	w0, #1                          ; =0x1
LBB0_28:
	ldur	x8, [x29, #-88]
Lloh9:
	adrp	x9, ___stack_chk_guard@GOTPAGE
Lloh10:
	ldr	x9, [x9, ___stack_chk_guard@GOTPAGEOFF]
Lloh11:
	ldr	x9, [x9]
	cmp	x9, x8
	b.ne	LBB0_30
; %bb.29:
	ldp	x29, x30, [sp, #352]            ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #336]            ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #320]            ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #304]            ; 16-byte Folded Reload
	ldp	x26, x25, [sp, #288]            ; 16-byte Folded Reload
	ldp	x28, x27, [sp, #272]            ; 16-byte Folded Reload
	add	sp, sp, #368
	ret
LBB0_30:
	bl	___stack_chk_fail
	.loh AdrpLdrGotLdr	Lloh0, Lloh1, Lloh2
	.loh AdrpAdd	Lloh3, Lloh4
	.loh AdrpAdd	Lloh7, Lloh8
	.loh AdrpAdd	Lloh5, Lloh6
	.loh AdrpLdrGotLdr	Lloh9, Lloh10, Lloh11
	.cfi_endproc
                                        ; -- End function
	.globl	_main                           ; -- Begin function main
	.p2align	2
_main:                                  ; @main
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #336
	stp	d9, d8, [sp, #224]              ; 16-byte Folded Spill
	stp	x28, x27, [sp, #240]            ; 16-byte Folded Spill
	stp	x26, x25, [sp, #256]            ; 16-byte Folded Spill
	stp	x24, x23, [sp, #272]            ; 16-byte Folded Spill
	stp	x22, x21, [sp, #288]            ; 16-byte Folded Spill
	stp	x20, x19, [sp, #304]            ; 16-byte Folded Spill
	stp	x29, x30, [sp, #320]            ; 16-byte Folded Spill
	add	x29, sp, #320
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
Lloh12:
	adrp	x0, l_.str.1@PAGE
Lloh13:
	add	x0, x0, l_.str.1@PAGEOFF
Lloh14:
	adrp	x1, l_.str.2@PAGE
Lloh15:
	add	x1, x1, l_.str.2@PAGEOFF
	bl	_fopen
	cbz	x0, LBB1_39
; %bb.1:
	mov	x21, x0
Lloh16:
	adrp	x8, l_.str.11@PAGE
Lloh17:
	add	x8, x8, l_.str.11@PAGEOFF
Lloh18:
	adrp	x9, l_.str.10@PAGE
Lloh19:
	add	x9, x9, l_.str.10@PAGEOFF
Lloh20:
	adrp	x10, l_.str.9@PAGE
Lloh21:
	add	x10, x10, l_.str.9@PAGEOFF
Lloh22:
	adrp	x11, l_.str.8@PAGE
Lloh23:
	add	x11, x11, l_.str.8@PAGEOFF
	stp	x9, x8, [sp, #48]
Lloh24:
	adrp	x8, l_.str.7@PAGE
Lloh25:
	add	x8, x8, l_.str.7@PAGEOFF
Lloh26:
	adrp	x9, l_.str.6@PAGE
Lloh27:
	add	x9, x9, l_.str.6@PAGEOFF
	stp	x11, x10, [sp, #32]
Lloh28:
	adrp	x10, l_.str.5@PAGE
Lloh29:
	add	x10, x10, l_.str.5@PAGEOFF
Lloh30:
	adrp	x11, l_.str.4@PAGE
Lloh31:
	add	x11, x11, l_.str.4@PAGEOFF
	stp	x9, x8, [sp, #16]
	stp	x11, x10, [sp]
Lloh32:
	adrp	x0, l_.str.3@PAGE
Lloh33:
	add	x0, x0, l_.str.3@PAGEOFF
	bl	_printf
	stp	xzr, xzr, [sp, #152]
	sub	x1, x29, #128
	sub	x2, x29, #136
	sub	x3, x29, #144
	sub	x4, x29, #148
	mov	x0, x21
	bl	_read_trade
	cbz	w0, LBB1_7
; %bb.2:
Lloh34:
	adrp	x19, _trades@PAGE+16
Lloh35:
	add	x19, x19, _trades@PAGEOFF+16
	mov	w25, #1                         ; =0x1
	mov	x8, #236961935654912            ; =0xd78400000000
	movk	x8, #16791, lsl #48
	fmov	d8, x8
	mov	w20, #6913                      ; =0x1b01
	movk	w20, #183, lsl #16
LBB1_3:                                 ; =>This Inner Loop Header: Depth=1
	ldur	x8, [x29, #-128]
	ldur	d0, [x29, #-136]
	fmul	d0, d0, d8
	fcvtas	x9, d0
	stp	x8, x9, [x19, #-16]
	ldur	d0, [x29, #-144]
	str	d0, [x19]
	ldur	w8, [x29, #-148]
	str	w8, [x19, #8]
	sub	x1, x29, #128
	sub	x2, x29, #136
	sub	x3, x29, #144
	sub	x4, x29, #148
	mov	x0, x21
	bl	_read_trade
	cbz	w0, LBB1_8
; %bb.4:                                ;   in Loop: Header=BB1_3 Depth=1
	add	x19, x19, #32
	add	x25, x25, #1
	cmp	x25, x20
	b.ne	LBB1_3
; %bb.5:
Lloh36:
	adrp	x0, l_str.18@PAGE
Lloh37:
	add	x0, x0, l_str.18@PAGEOFF
	bl	_puts
	mov	x0, x21
	bl	_fclose
LBB1_6:
	mov	w0, #1                          ; =0x1
	b	LBB1_38
LBB1_7:
	mov	x25, #0                         ; =0x0
LBB1_8:
	str	x21, [sp, #80]                  ; 8-byte Folded Spill
	str	x25, [sp]
Lloh38:
	adrp	x0, l_.str.13@PAGE
Lloh39:
	add	x0, x0, l_.str.13@PAGEOFF
	bl	_printf
	sub	x1, x29, #120
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x9, x8, [x29, #-120]
	stp	x9, x8, [sp, #64]               ; 16-byte Folded Spill
	cbz	x25, LBB1_34
; %bb.9:
	stp	xzr, xzr, [sp, #88]             ; 16-byte Folded Spill
	mov	x26, #0                         ; =0x0
	mov	x10, #0                         ; =0x0
	str	wzr, [sp, #132]                 ; 4-byte Folded Spill
	str	wzr, [sp, #108]                 ; 4-byte Folded Spill
Lloh40:
	adrp	x9, _trades@PAGE
Lloh41:
	add	x9, x9, _trades@PAGEOFF
	mov	x8, #-6136                      ; =0xffffffffffffe808
	add	x28, x9, x8
	sub	x24, x9, #1080
	mov	x22, #-34                       ; =0xffffffffffffffde
	mov	x23, #-1                        ; =0xffffffffffffffff
	mov	x19, #-199                      ; =0xffffffffffffff39
	mov	x8, #236961935654912            ; =0xd78400000000
	movk	x8, #16791, lsl #48
	fmov	d9, x8
	str	x25, [sp, #112]                 ; 8-byte Folded Spill
	b	LBB1_12
LBB1_10:                                ;   in Loop: Header=BB1_12 Depth=1
	ldr	x8, [sp, #144]                  ; 8-byte Folded Reload
LBB1_11:                                ;   in Loop: Header=BB1_12 Depth=1
	add	x26, x26, #1
	ldr	w9, [sp, #132]                  ; 4-byte Folded Reload
	strb	w9, [x25, #28]
	add	x22, x22, #1
	sub	x23, x23, #1
	add	x24, x24, #32
	add	x19, x19, #1
	add	x28, x28, #32
	mov	x10, x8
	ldr	x25, [sp, #112]                 ; 8-byte Folded Reload
	cmp	x26, x25
	b.eq	LBB1_35
LBB1_12:                                ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB1_16 Depth 2
                                        ;     Child Loop BB1_19 Depth 2
                                        ;     Child Loop BB1_24 Depth 2
                                        ;     Child Loop BB1_27 Depth 2
	cmp	x19, x26
	csel	x8, x19, x26, lo
	str	x8, [sp, #120]                  ; 8-byte Folded Spill
	cmp	x22, x26
	csel	x27, x22, x26, lo
	subs	x8, x26, #34
	subs	x8, x8, x26
	csel	x21, xzr, x8, lo
	sub	x8, x26, #199
	subs	x8, x8, x26
	csel	x8, xzr, x8, lo
	stp	x8, x10, [sp, #136]             ; 16-byte Folded Spill
Lloh42:
	adrp	x8, _trades@PAGE
Lloh43:
	add	x8, x8, _trades@PAGEOFF
	add	x25, x8, x26, lsl #5
	ldr	x20, [x25]
	ldp	d0, d1, [x25, #8]
	scvtf	d0, d0
	fdiv	d8, d0, d9
	add	x0, sp, #160
	add	x1, sp, #152
	mov.16b	v0, v8
	bl	_vwap
	mov.16b	v0, v8
	mov	x0, x20
	bl	_update_ohlc
	subs	x9, x26, #34
	b.lo	LBB1_10
; %bb.13:                               ;   in Loop: Header=BB1_12 Depth=1
	add	x8, x21, #35
	cmp	x8, #9
	b.hs	LBB1_15
; %bb.14:                               ;   in Loop: Header=BB1_12 Depth=1
	mov	x8, #0                          ; =0x0
	b	LBB1_18
LBB1_15:                                ;   in Loop: Header=BB1_12 Depth=1
	ands	x10, x8, #0x7
	mov	w11, #8                         ; =0x8
	csel	x10, x11, x10, eq
	sub	x8, x8, x10
	add	x9, x9, x8
	add	x8, x27, x23
	add	x8, x10, x8
	movi.2d	v0, #0000000000000000
	mov	x10, x24
	movi.2d	v1, #0000000000000000
	movi.2d	v2, #0000000000000000
	movi.2d	v3, #0000000000000000
LBB1_16:                                ;   Parent Loop BB1_12 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	add	x11, x10, #32
	add	x12, x10, #96
	add	x13, x10, #160
	add	x14, x10, #224
	ldr	d4, [x10]
	ld1.d	{ v4 }[1], [x11]
	ldr	d5, [x10, #64]
	ld1.d	{ v5 }[1], [x12]
	ldr	d6, [x10, #128]
	ld1.d	{ v6 }[1], [x13]
	ldr	d7, [x10, #192]
	ld1.d	{ v7 }[1], [x14]
	add.2d	v0, v4, v0
	add.2d	v1, v5, v1
	add.2d	v2, v6, v2
	add.2d	v3, v7, v3
	add	x10, x10, #256
	adds	x8, x8, #8
	b.ne	LBB1_16
; %bb.17:                               ;   in Loop: Header=BB1_12 Depth=1
	add.2d	v0, v1, v0
	add.2d	v0, v2, v0
	add.2d	v0, v3, v0
	addp.2d	d0, v0
	fmov	x8, d0
LBB1_18:                                ;   in Loop: Header=BB1_12 Depth=1
	ldr	x13, [sp, #136]                 ; 8-byte Folded Reload
	add	x10, x13, #200
	sub	x11, x9, #1
Lloh44:
	adrp	x12, _trades@PAGE
Lloh45:
	add	x12, x12, _trades@PAGEOFF
	add	x9, x12, x9, lsl #5
	add	x9, x9, #8
LBB1_19:                                ;   Parent Loop BB1_12 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldr	x12, [x9], #32
	add	x8, x12, x8
	add	x11, x11, #1
	cmp	x11, x26
	b.lo	LBB1_19
; %bb.20:                               ;   in Loop: Header=BB1_12 Depth=1
	subs	x9, x26, #199
	b.lo	LBB1_10
; %bb.21:                               ;   in Loop: Header=BB1_12 Depth=1
	cmp	x10, #9
	b.hs	LBB1_23
; %bb.22:                               ;   in Loop: Header=BB1_12 Depth=1
	mov	x10, #0                         ; =0x0
	b	LBB1_26
LBB1_23:                                ;   in Loop: Header=BB1_12 Depth=1
	ands	x11, x13, #0x7
	mov	w12, #8                         ; =0x8
	csel	x11, x12, x11, eq
	sub	x10, x10, x11
	add	x9, x9, x10
	ldr	x10, [sp, #120]                 ; 8-byte Folded Reload
	add	x10, x11, x10
	add	x10, x10, x23
	movi.2d	v0, #0000000000000000
	mov	x11, x28
	movi.2d	v1, #0000000000000000
	movi.2d	v2, #0000000000000000
	movi.2d	v3, #0000000000000000
LBB1_24:                                ;   Parent Loop BB1_12 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	sub	x12, x11, #192
	sub	x13, x11, #128
	sub	x14, x11, #64
	ldur	d4, [x11, #-224]
	ld1.d	{ v4 }[1], [x12]
	ldur	d5, [x11, #-160]
	ld1.d	{ v5 }[1], [x13]
	ldur	d6, [x11, #-96]
	ld1.d	{ v6 }[1], [x14]
	ldur	d7, [x11, #-32]
	ld1.d	{ v7 }[1], [x11]
	add.2d	v0, v4, v0
	add.2d	v1, v5, v1
	add.2d	v2, v6, v2
	add.2d	v3, v7, v3
	add	x11, x11, #256
	adds	x10, x10, #8
	b.ne	LBB1_24
; %bb.25:                               ;   in Loop: Header=BB1_12 Depth=1
	add.2d	v0, v1, v0
	add.2d	v0, v2, v0
	add.2d	v0, v3, v0
	addp.2d	d0, v0
	fmov	x10, d0
LBB1_26:                                ;   in Loop: Header=BB1_12 Depth=1
	mov	w11, #200                       ; =0xc8
	mul	x8, x8, x11
	sub	x11, x9, #1
Lloh46:
	adrp	x12, _trades@PAGE
Lloh47:
	add	x12, x12, _trades@PAGEOFF
	add	x9, x12, x9, lsl #5
	add	x9, x9, #8
LBB1_27:                                ;   Parent Loop BB1_12 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldr	x12, [x9], #32
	add	x10, x12, x10
	add	x11, x11, #1
	cmp	x11, x26
	b.lo	LBB1_27
; %bb.28:                               ;   in Loop: Header=BB1_12 Depth=1
	mov	x9, #-35                        ; =0xffffffffffffffdd
	madd	x8, x10, x9, x8
	ldr	w9, [sp, #108]                  ; 4-byte Folded Reload
	cbz	w9, LBB1_33
; %bb.29:                               ;   in Loop: Header=BB1_12 Depth=1
	ldr	x9, [sp, #144]                  ; 8-byte Folded Reload
	cmp	x9, #0
	b.gt	LBB1_32
; %bb.30:                               ;   in Loop: Header=BB1_12 Depth=1
	cmp	x8, #1
	b.lt	LBB1_32
; %bb.31:                               ;   in Loop: Header=BB1_12 Depth=1
	ldr	x9, [sp, #88]                   ; 8-byte Folded Reload
	add	w9, w9, #1
	str	x9, [sp, #88]                   ; 8-byte Folded Spill
	mov	w9, #1                          ; =0x1
	str	w9, [sp, #108]                  ; 4-byte Folded Spill
	str	w9, [sp, #132]                  ; 4-byte Folded Spill
	b	LBB1_11
LBB1_32:                                ;   in Loop: Header=BB1_12 Depth=1
	cmn	x9, #1
	cset	w9, gt
	cmp	x8, #0
	cset	w10, lt
	ands	w9, w9, w10
	ldr	w10, [sp, #132]                 ; 4-byte Folded Reload
	csinv	w10, w10, wzr, eq
	str	w10, [sp, #132]                 ; 4-byte Folded Spill
	ldr	x10, [sp, #96]                  ; 8-byte Folded Reload
	add	w10, w10, w9
	str	x10, [sp, #96]                  ; 8-byte Folded Spill
LBB1_33:                                ;   in Loop: Header=BB1_12 Depth=1
	mov	w9, #1                          ; =0x1
	str	w9, [sp, #108]                  ; 4-byte Folded Spill
	b	LBB1_11
LBB1_34:
	stp	xzr, xzr, [sp, #88]             ; 16-byte Folded Spill
LBB1_35:
	sub	x1, x29, #120
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x8, x9, [x29, #-120]
	ldp	x10, x11, [sp, #64]             ; 16-byte Folded Reload
	sub	x8, x8, x10
	mov	w10, #51712                     ; =0xca00
	movk	w10, #15258, lsl #16
	sub	x9, x9, x11
	madd	x8, x8, x10, x9
	scvtf	d0, x8
	mov	x8, #145685290680320            ; =0x848000000000
	movk	x8, #16686, lsl #48
	fmov	d1, x8
	fdiv	d0, d0, d1
	str	d0, [sp]
Lloh48:
	adrp	x0, l_.str.14@PAGE
Lloh49:
	add	x0, x0, l_.str.14@PAGEOFF
	bl	_printf
	ldr	x0, [sp, #80]                   ; 8-byte Folded Reload
	bl	_fclose
Lloh50:
	adrp	x8, _ohlc_trades@GOTPAGE
Lloh51:
	ldr	x8, [x8, _ohlc_trades@GOTPAGEOFF]
Lloh52:
	ldr	w8, [x8]
	cmp	w8, #0
	b.le	LBB1_37
; %bb.36:
	bl	_save_ohlc_bar
LBB1_37:
Lloh53:
	adrp	x0, l_str@PAGE
Lloh54:
	add	x0, x0, l_str@PAGEOFF
	bl	_puts
	ldr	x8, [sp, #88]                   ; 8-byte Folded Reload
	str	x8, [sp]
Lloh55:
	adrp	x0, l_.str.16@PAGE
Lloh56:
	add	x0, x0, l_.str.16@PAGEOFF
	bl	_printf
	ldr	x8, [sp, #96]                   ; 8-byte Folded Reload
	str	x8, [sp]
Lloh57:
	adrp	x0, l_.str.17@PAGE
Lloh58:
	add	x0, x0, l_.str.17@PAGEOFF
	bl	_printf
	mov	w0, #0                          ; =0x0
LBB1_38:
	ldp	x29, x30, [sp, #320]            ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #304]            ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #288]            ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #272]            ; 16-byte Folded Reload
	ldp	x26, x25, [sp, #256]            ; 16-byte Folded Reload
	ldp	x28, x27, [sp, #240]            ; 16-byte Folded Reload
	ldp	d9, d8, [sp, #224]              ; 16-byte Folded Reload
	add	sp, sp, #336
	ret
LBB1_39:
Lloh59:
	adrp	x0, l_.str.1@PAGE
Lloh60:
	add	x0, x0, l_.str.1@PAGEOFF
	bl	_perror
	b	LBB1_6
	.loh AdrpAdd	Lloh14, Lloh15
	.loh AdrpAdd	Lloh12, Lloh13
	.loh AdrpAdd	Lloh32, Lloh33
	.loh AdrpAdd	Lloh30, Lloh31
	.loh AdrpAdd	Lloh28, Lloh29
	.loh AdrpAdd	Lloh26, Lloh27
	.loh AdrpAdd	Lloh24, Lloh25
	.loh AdrpAdd	Lloh22, Lloh23
	.loh AdrpAdd	Lloh20, Lloh21
	.loh AdrpAdd	Lloh18, Lloh19
	.loh AdrpAdd	Lloh16, Lloh17
	.loh AdrpAdd	Lloh34, Lloh35
	.loh AdrpAdd	Lloh36, Lloh37
	.loh AdrpAdd	Lloh38, Lloh39
	.loh AdrpAdd	Lloh40, Lloh41
	.loh AdrpAdd	Lloh42, Lloh43
	.loh AdrpAdd	Lloh44, Lloh45
	.loh AdrpAdd	Lloh46, Lloh47
	.loh AdrpLdrGotLdr	Lloh50, Lloh51, Lloh52
	.loh AdrpAdd	Lloh48, Lloh49
	.loh AdrpAdd	Lloh57, Lloh58
	.loh AdrpAdd	Lloh55, Lloh56
	.loh AdrpAdd	Lloh53, Lloh54
	.loh AdrpAdd	Lloh59, Lloh60
	.cfi_endproc
                                        ; -- End function
	.section	__TEXT,__cstring,cstring_literals
l_.str:                                 ; @.str
	.asciz	",\n"

l_.str.1:                               ; @.str.1
	.asciz	"../csv_files/stress_full.csv"

l_.str.2:                               ; @.str.2
	.asciz	"r"

l_.str.3:                               ; @.str.3
	.asciz	"%-8s %16s %16s %-6s %16s %16s %16s %-6s\n"

l_.str.4:                               ; @.str.4
	.asciz	"trade"

l_.str.5:                               ; @.str.5
	.asciz	"price"

l_.str.6:                               ; @.str.6
	.asciz	"qty"

l_.str.7:                               ; @.str.7
	.asciz	"is_buy"

l_.str.8:                               ; @.str.8
	.asciz	"VWAP"

l_.str.9:                               ; @.str.9
	.asciz	"SMA_short"

l_.str.10:                              ; @.str.10
	.asciz	"SMA_long"

l_.str.11:                              ; @.str.11
	.asciz	"signal"

.zerofill __DATA,__bss,_trades,384000000,3 ; @trades
l_.str.13:                              ; @.str.13
	.asciz	"Loaded %zu trades into memory\n"

l_.str.14:                              ; @.str.14
	.asciz	"Processing time: %.3f ms\n"

l_.str.16:                              ; @.str.16
	.asciz	"Total BUY Signals: %d\n"

l_.str.17:                              ; @.str.17
	.asciz	"Total SELL Signals: %d\n"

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
	.asciz	"\n--- Signal Summary ---"

l_str.18:                               ; @str.18
	.asciz	"Error: Too many trades!"

.subsections_via_symbols
