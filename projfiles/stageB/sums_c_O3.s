	.build_version macos, 26, 0	sdk_version 26, 5
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_sums_c                         ; -- Begin function sums_c
	.p2align	2
_sums_c:                                ; @sums_c
	.cfi_startproc
; %bb.0:
	cbz	x2, LBB0_3
; %bb.1:
	cmp	x2, #4
	b.hs	LBB0_4
; %bb.2:
	mov	x8, #0                          ; =0x0
	movi.2d	v0, #0000000000000000
	movi.2d	v1, #0000000000000000
	b	LBB0_7
LBB0_3:
	movi.2d	v1, #0000000000000000
	movi.2d	v0, #0000000000000000
	str	d1, [x3]
	str	d0, [x4]
	ret
LBB0_4:
	and	x8, x2, #0xfffffffffffffffc
	add	x9, x0, #16
	add	x10, x1, #16
	movi.2d	v0, #0000000000000000
	mov	x11, x8
	movi.2d	v1, #0000000000000000
LBB0_5:                                 ; =>This Inner Loop Header: Depth=1
	ldp	d2, d3, [x9, #-16]
	ldp	d4, d5, [x9], #32
	ldp	d6, d7, [x10, #-16]
	ldp	d16, d17, [x10], #32
	fmul	d2, d2, d6
	fmul	d3, d3, d7
	fmul	d4, d4, d16
	fmul	d5, d5, d17
	fadd	d0, d0, d6
	fadd	d0, d0, d7
	fadd	d0, d0, d16
	fadd	d0, d0, d17
	fadd	d1, d1, d2
	fadd	d1, d1, d3
	fadd	d1, d1, d4
	fadd	d1, d1, d5
	subs	x11, x11, #4
	b.ne	LBB0_5
; %bb.6:
	cmp	x2, x8
	b.eq	LBB0_9
LBB0_7:
	sub	x9, x2, x8
	lsl	x10, x8, #3
	add	x8, x1, x10
	add	x10, x0, x10
LBB0_8:                                 ; =>This Inner Loop Header: Depth=1
	ldr	d2, [x10], #8
	ldr	d3, [x8], #8
	fmadd	d1, d2, d3, d1
	fadd	d0, d0, d3
	subs	x9, x9, #1
	b.ne	LBB0_8
LBB0_9:
	str	d1, [x3]
	str	d0, [x4]
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	_vwap_c                         ; -- Begin function vwap_c
	.p2align	2
_vwap_c:                                ; @vwap_c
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
	.globl	_vwap_c_restrict                ; -- Begin function vwap_c_restrict
	.p2align	2
_vwap_c_restrict:                       ; @vwap_c_restrict
	.cfi_startproc
; %bb.0:
	ldr	d2, [x0]
	fmadd	d0, d0, d1, d2
	str	d0, [x0]
	ldr	d2, [x1]
	fadd	d1, d1, d2
	str	d1, [x1]
	fdiv	d0, d0, d1
	ret
	.cfi_endproc
                                        ; -- End function
.subsections_via_symbols
