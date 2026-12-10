	.build_version macos, 26, 0	sdk_version 26, 5
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_update_sma_running_c           ; -- Begin function update_sma_running_c
	.p2align	2
_update_sma_running_c:                  ; @update_sma_running_c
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
	.globl	_update_sma_running_c_restrict  ; -- Begin function update_sma_running_c_restrict
	.p2align	2
_update_sma_running_c_restrict:         ; @update_sma_running_c_restrict
	.cfi_startproc
; %bb.0:
	sdiv	w8, w0, w3
	msub	w8, w8, w3, w0
	ldr	d1, [x1, w8, sxtw #3]
	ldr	d2, [x2]
	fsub	d1, d2, d1
	str	d0, [x1, w8, sxtw #3]
	fadd	d0, d0, d1
	str	d0, [x2]
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	_signal_check_c                 ; -- Begin function signal_check_c
	.p2align	2
_signal_check_c:                        ; @signal_check_c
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
	ldr	w8, [x1, #8]
	cbz	w8, LBB2_8
; %bb.1:
	ldr	d1, [x1]
	fcmp	d0, #0.0
	b.le	LBB2_4
; %bb.2:
	fcmp	d1, #0.0
	b.hi	LBB2_4
; %bb.3:
	ldr	w8, [x1, #12]
	add	w8, w8, #1
	str	w8, [x1, #12]
	mov	w8, #1                          ; =0x1
	b	LBB2_7
LBB2_4:
	fcmp	d0, #0.0
	b.pl	LBB2_8
; %bb.5:
	fcmp	d1, #0.0
	b.lt	LBB2_8
; %bb.6:
	ldr	w8, [x1, #16]
	add	w8, w8, #1
	str	w8, [x1, #16]
	mov	w8, #-1                         ; =0xffffffff
LBB2_7:
	str	w8, [x0]
LBB2_8:
	str	d0, [x1]
	mov	w8, #1                          ; =0x1
	str	w8, [x1, #8]
	ret
	.cfi_endproc
                                        ; -- End function
.subsections_via_symbols
