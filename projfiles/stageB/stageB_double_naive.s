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
	sub	sp, sp, #320
	stp	d13, d12, [sp, #176]            ; 16-byte Folded Spill
	stp	d11, d10, [sp, #192]            ; 16-byte Folded Spill
	stp	d9, d8, [sp, #208]              ; 16-byte Folded Spill
	stp	x28, x27, [sp, #224]            ; 16-byte Folded Spill
	stp	x26, x25, [sp, #240]            ; 16-byte Folded Spill
	stp	x24, x23, [sp, #256]            ; 16-byte Folded Spill
	stp	x22, x21, [sp, #272]            ; 16-byte Folded Spill
	stp	x20, x19, [sp, #288]            ; 16-byte Folded Spill
	stp	x29, x30, [sp, #304]            ; 16-byte Folded Spill
	add	x29, sp, #304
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
	.cfi_offset b12, -136
	.cfi_offset b13, -144
Lloh12:
	adrp	x0, l_.str.1@PAGE
Lloh13:
	add	x0, x0, l_.str.1@PAGEOFF
Lloh14:
	adrp	x1, l_.str.2@PAGE
Lloh15:
	add	x1, x1, l_.str.2@PAGEOFF
	bl	_fopen
	cbz	x0, LBB1_29
; %bb.1:
	mov	x19, x0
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
	stp	xzr, xzr, [sp, #104]
	add	x1, sp, #144
	add	x2, sp, #136
	add	x3, sp, #128
	add	x4, sp, #124
	mov	x0, x19
	bl	_read_trade
	cbz	w0, LBB1_7
; %bb.2:
Lloh34:
	adrp	x20, _trades@PAGE+16
Lloh35:
	add	x20, x20, _trades@PAGEOFF+16
	mov	w21, #1                         ; =0x1
	mov	w22, #6913                      ; =0x1b01
	movk	w22, #183, lsl #16
LBB1_3:                                 ; =>This Inner Loop Header: Depth=1
	ldr	x8, [sp, #144]
	stur	x8, [x20, #-16]
	ldp	d1, d0, [sp, #128]
	stp	d0, d1, [x20, #-8]
	ldr	w8, [sp, #124]
	str	w8, [x20, #8]
	add	x1, sp, #144
	add	x2, sp, #136
	add	x3, sp, #128
	add	x4, sp, #124
	mov	x0, x19
	bl	_read_trade
	cbz	w0, LBB1_8
; %bb.4:                                ;   in Loop: Header=BB1_3 Depth=1
	add	x20, x20, #32
	add	x21, x21, #1
	cmp	x21, x22
	b.ne	LBB1_3
; %bb.5:
Lloh36:
	adrp	x0, l_str.18@PAGE
Lloh37:
	add	x0, x0, l_str.18@PAGEOFF
	bl	_puts
	mov	x0, x19
	bl	_fclose
LBB1_6:
	mov	w0, #1                          ; =0x1
	b	LBB1_28
LBB1_7:
	mov	x21, #0                         ; =0x0
LBB1_8:
	str	x21, [sp]
Lloh38:
	adrp	x0, l_.str.13@PAGE
Lloh39:
	add	x0, x0, l_.str.13@PAGEOFF
	bl	_printf
	add	x1, sp, #152
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x9, x8, [sp, #152]
	stp	x9, x8, [sp, #72]               ; 16-byte Folded Spill
	cbz	x21, LBB1_24
; %bb.9:
	stp	xzr, xzr, [sp, #88]             ; 16-byte Folded Spill
	mov	x26, #0                         ; =0x0
	mov	w22, #0                         ; =0x0
Lloh40:
	adrp	x9, _trades@PAGE
Lloh41:
	add	x9, x9, _trades@PAGEOFF
	mov	x8, #-6360                      ; =0xffffffffffffe728
	add	x28, x9, x8
	sub	x24, x9, #1080
	movi.2d	v9, #0000000000000000
	mov	x25, #-35                       ; =0xffffffffffffffdd
	mov	x8, #140737488355328            ; =0x800000000000
	movk	x8, #16449, lsl #48
	fmov	d10, x8
	mov	x8, #-4582131145872769024       ; =0xc069000000000000
	fmov	d11, x8
	mov	x8, #60813                      ; =0xed8d
	movk	x8, #41141, lsl #16
	movk	x8, #50935, lsl #32
	movk	x8, #16048, lsl #48
	fmov	d12, x8
	movi.2d	v13, #0000000000000000
	mov	x23, #-200                      ; =0xffffffffffffff38
	b	LBB1_12
LBB1_10:                                ;   in Loop: Header=BB1_12 Depth=1
	mov.16b	v0, v13
LBB1_11:                                ;   in Loop: Header=BB1_12 Depth=1
	add	x26, x26, #1
	add	x25, x25, #1
	strb	wzr, [x27, #28]
	add	x24, x24, #32
	add	x23, x23, #1
	add	x28, x28, #32
	mov.16b	v13, v0
	cmp	x26, x21
	b.eq	LBB1_25
LBB1_12:                                ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB1_14 Depth 2
                                        ;     Child Loop BB1_17 Depth 2
Lloh42:
	adrp	x8, _trades@PAGE
Lloh43:
	add	x8, x8, _trades@PAGEOFF
	add	x27, x8, x26, lsl #5
	ldr	x20, [x27]
	ldp	d8, d1, [x27, #8]
	add	x0, sp, #112
	add	x1, sp, #104
	mov.16b	v0, v8
	bl	_vwap
	mov.16b	v0, v8
	mov	x0, x20
	bl	_update_ohlc
	cmp	x26, #34
	b.lo	LBB1_10
; %bb.13:                               ;   in Loop: Header=BB1_12 Depth=1
	movi.2d	v0, #0000000000000000
	mov	x8, x24
	mov	x9, x25
LBB1_14:                                ;   Parent Loop BB1_12 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldr	d1, [x8], #32
	fadd	d0, d0, d1
	add	x9, x9, #1
	cmp	x9, x26
	b.lo	LBB1_14
; %bb.15:                               ;   in Loop: Header=BB1_12 Depth=1
	cmp	x26, #199
	b.lo	LBB1_10
; %bb.16:                               ;   in Loop: Header=BB1_12 Depth=1
	movi.2d	v1, #0000000000000000
	mov	x8, x28
	mov	x9, x23
	fdiv	d0, d0, d10
LBB1_17:                                ;   Parent Loop BB1_12 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldr	d2, [x8], #32
	fadd	d1, d1, d2
	add	x9, x9, #1
	cmp	x9, x26
	b.lo	LBB1_17
; %bb.18:                               ;   in Loop: Header=BB1_12 Depth=1
	fdiv	d1, d1, d11
	fadd	d0, d0, d1
	fabs	d1, d0
	fcmp	d1, d12
	fcsel	d0, d9, d0, mi
	cbz	w22, LBB1_23
; %bb.19:                               ;   in Loop: Header=BB1_12 Depth=1
	fcmp	d13, #0.0
	b.hi	LBB1_22
; %bb.20:                               ;   in Loop: Header=BB1_12 Depth=1
	fcmp	d0, #0.0
	b.le	LBB1_22
; %bb.21:                               ;   in Loop: Header=BB1_12 Depth=1
	ldr	x8, [sp, #88]                   ; 8-byte Folded Reload
	add	w8, w8, #1
	str	x8, [sp, #88]                   ; 8-byte Folded Spill
	b	LBB1_23
LBB1_22:                                ;   in Loop: Header=BB1_12 Depth=1
	fcmp	d13, #0.0
	cset	w8, ge
	fcmp	d0, #0.0
	csel	w8, wzr, w8, pl
	ldr	x9, [sp, #96]                   ; 8-byte Folded Reload
	add	w9, w9, w8
	str	x9, [sp, #96]                   ; 8-byte Folded Spill
LBB1_23:                                ;   in Loop: Header=BB1_12 Depth=1
	mov	w22, #1                         ; =0x1
	b	LBB1_11
LBB1_24:
	stp	xzr, xzr, [sp, #88]             ; 16-byte Folded Spill
LBB1_25:
	add	x1, sp, #152
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x8, x9, [sp, #152]
	ldp	x10, x11, [sp, #72]             ; 16-byte Folded Reload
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
Lloh44:
	adrp	x0, l_.str.14@PAGE
Lloh45:
	add	x0, x0, l_.str.14@PAGEOFF
	bl	_printf
	mov	x0, x19
	bl	_fclose
Lloh46:
	adrp	x8, _ohlc_trades@GOTPAGE
Lloh47:
	ldr	x8, [x8, _ohlc_trades@GOTPAGEOFF]
Lloh48:
	ldr	w8, [x8]
	cmp	w8, #0
	b.le	LBB1_27
; %bb.26:
	bl	_save_ohlc_bar
LBB1_27:
Lloh49:
	adrp	x0, l_str@PAGE
Lloh50:
	add	x0, x0, l_str@PAGEOFF
	bl	_puts
	ldr	x8, [sp, #88]                   ; 8-byte Folded Reload
	str	x8, [sp]
Lloh51:
	adrp	x0, l_.str.16@PAGE
Lloh52:
	add	x0, x0, l_.str.16@PAGEOFF
	bl	_printf
	ldr	x8, [sp, #96]                   ; 8-byte Folded Reload
	str	x8, [sp]
Lloh53:
	adrp	x0, l_.str.17@PAGE
Lloh54:
	add	x0, x0, l_.str.17@PAGEOFF
	bl	_printf
	mov	w0, #0                          ; =0x0
LBB1_28:
	ldp	x29, x30, [sp, #304]            ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #288]            ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #272]            ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #256]            ; 16-byte Folded Reload
	ldp	x26, x25, [sp, #240]            ; 16-byte Folded Reload
	ldp	x28, x27, [sp, #224]            ; 16-byte Folded Reload
	ldp	d9, d8, [sp, #208]              ; 16-byte Folded Reload
	ldp	d11, d10, [sp, #192]            ; 16-byte Folded Reload
	ldp	d13, d12, [sp, #176]            ; 16-byte Folded Reload
	add	sp, sp, #320
	ret
LBB1_29:
Lloh55:
	adrp	x0, l_.str.1@PAGE
Lloh56:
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
	.loh AdrpLdrGotLdr	Lloh46, Lloh47, Lloh48
	.loh AdrpAdd	Lloh44, Lloh45
	.loh AdrpAdd	Lloh53, Lloh54
	.loh AdrpAdd	Lloh51, Lloh52
	.loh AdrpAdd	Lloh49, Lloh50
	.loh AdrpAdd	Lloh55, Lloh56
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
