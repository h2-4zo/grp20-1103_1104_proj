	.build_version macos, 26, 0	sdk_version 27, 0
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_main                           ; -- Begin function main
	.p2align	2
_main:                                  ; @main
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #80
	stp	x29, x30, [sp, #64]             ; 16-byte Folded Spill
	add	x29, sp, #64
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	stur	wzr, [x29, #-4]
	stur	wzr, [x29, #-8]
	b	LBB0_1
LBB0_1:                                 ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB0_4 Depth 2
	ldur	w8, [x29, #-8]
	cbnz	w8, LBB0_16
	b	LBB0_2
LBB0_2:                                 ;   in Loop: Header=BB0_1 Depth=1
	adrp	x0, l_.str@PAGE
	add	x0, x0, l_.str@PAGEOFF
	bl	_printf
	mov	x9, sp
	adrp	x8, _n@GOTPAGE
	ldr	x8, [x8, _n@GOTPAGEOFF]
	str	x8, [x9]
	adrp	x0, l_.str.1@PAGE
	add	x0, x0, l_.str.1@PAGEOFF
	bl	_scanf
	subs	w8, w0, #1
	b.eq	LBB0_11
	b	LBB0_3
LBB0_3:                                 ;   in Loop: Header=BB0_1 Depth=1
	adrp	x0, l_.str.2@PAGE
	add	x0, x0, l_.str.2@PAGEOFF
	bl	_printf
	b	LBB0_4
LBB0_4:                                 ;   Parent Loop BB0_1 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	bl	_getchar
	stur	w0, [x29, #-28]
	mov	w8, #0                          ; =0x0
	subs	w9, w0, #10
	str	w8, [sp, #20]                   ; 4-byte Folded Spill
	b.eq	LBB0_6
	b	LBB0_5
LBB0_5:                                 ;   in Loop: Header=BB0_4 Depth=2
	ldur	w8, [x29, #-28]
	adds	w8, w8, #1
	cset	w8, ne
	str	w8, [sp, #20]                   ; 4-byte Folded Spill
	b	LBB0_6
LBB0_6:                                 ;   in Loop: Header=BB0_4 Depth=2
	ldr	w8, [sp, #20]                   ; 4-byte Folded Reload
	tbz	w8, #0, LBB0_8
	b	LBB0_7
LBB0_7:                                 ;   in Loop: Header=BB0_4 Depth=2
	b	LBB0_4
LBB0_8:                                 ;   in Loop: Header=BB0_1 Depth=1
	ldur	w8, [x29, #-28]
	adds	w8, w8, #1
	b.ne	LBB0_10
	b	LBB0_9
LBB0_9:
	mov	w8, #1                          ; =0x1
	stur	w8, [x29, #-4]
	b	LBB0_21
LBB0_10:                                ;   in Loop: Header=BB0_1 Depth=1
	b	LBB0_1
LBB0_11:                                ;   in Loop: Header=BB0_1 Depth=1
	adrp	x8, _n@GOTPAGE
	ldr	x8, [x8, _n@GOTPAGEOFF]
	ldr	x8, [x8]
	mov	x9, #57600                      ; =0xe100
	movk	x9, #1525, lsl #16
	subs	x8, x8, x9
	b.eq	LBB0_13
	b	LBB0_12
LBB0_12:                                ;   in Loop: Header=BB0_1 Depth=1
	adrp	x0, l_.str.3@PAGE
	add	x0, x0, l_.str.3@PAGEOFF
	bl	_printf
	b	LBB0_14
LBB0_13:                                ;   in Loop: Header=BB0_1 Depth=1
	mov	w8, #1                          ; =0x1
	stur	w8, [x29, #-8]
	b	LBB0_14
LBB0_14:                                ;   in Loop: Header=BB0_1 Depth=1
	b	LBB0_15
LBB0_15:                                ;   in Loop: Header=BB0_1 Depth=1
	b	LBB0_1
LBB0_16:
	adrp	x0, l_.str.4@PAGE
	add	x0, x0, l_.str.4@PAGEOFF
	bl	_printf
	adrp	x8, _n@GOTPAGE
	ldr	x8, [x8, _n@GOTPAGEOFF]
	str	x8, [sp, #8]                    ; 8-byte Folded Spill
	ldr	x8, [x8]
	mov	x9, sp
	str	x8, [x9]
	adrp	x0, l_.str.5@PAGE
	add	x0, x0, l_.str.5@PAGEOFF
	bl	_printf
	bl	_led_init
	ldr	x8, [sp, #8]                    ; 8-byte Folded Reload
	ldr	x8, [x8]
	mov	x9, sp
	str	x8, [x9]
	adrp	x0, l_.str.6@PAGE
	add	x0, x0, l_.str.6@PAGEOFF
	bl	_printf
	mov	w0, #0                          ; =0x0
	bl	_led_on
	bl	_now_ns
	stur	x0, [x29, #-16]
	mov	x8, #1                          ; =0x1
	str	x8, [sp, #24]
	b	LBB0_17
LBB0_17:                                ; =>This Inner Loop Header: Depth=1
	ldr	x8, [sp, #24]
	adrp	x9, _n@GOTPAGE
	ldr	x9, [x9, _n@GOTPAGEOFF]
	ldr	x9, [x9]
	subs	x8, x8, x9
	b.gt	LBB0_20
	b	LBB0_18
LBB0_18:                                ;   in Loop: Header=BB0_17 Depth=1
	ldr	x10, [sp, #24]
	adrp	x9, _sum@PAGE
	ldr	x8, [x9, _sum@PAGEOFF]
	add	x8, x8, x10
	str	x8, [x9, _sum@PAGEOFF]
	b	LBB0_19
LBB0_19:                                ;   in Loop: Header=BB0_17 Depth=1
	ldr	x8, [sp, #24]
	add	x8, x8, #1
	str	x8, [sp, #24]
	b	LBB0_17
LBB0_20:
	bl	_now_ns
	stur	x0, [x29, #-24]
	mov	w0, #0                          ; =0x0
	bl	_led_off
	adrp	x8, _sum@PAGE
	ldr	x8, [x8, _sum@PAGEOFF]
	mov	x9, sp
	str	x8, [x9]
	adrp	x0, l_.str.7@PAGE
	add	x0, x0, l_.str.7@PAGEOFF
	bl	_printf
	ldur	x8, [x29, #-24]
	ldur	x9, [x29, #-16]
	subs	x8, x8, x9
	mov	x9, sp
	str	x8, [x9]
	adrp	x0, l_.str.8@PAGE
	add	x0, x0, l_.str.8@PAGEOFF
	bl	_printf
	ldur	x8, [x29, #-24]
	ldur	x9, [x29, #-16]
	subs	x8, x8, x9
	ucvtf	d0, x8
	mov	x8, #145685290680320            ; =0x848000000000
	movk	x8, #16686, lsl #48
	fmov	d1, x8
	fdiv	d0, d0, d1
	mov	x8, sp
	str	d0, [x8]
	adrp	x0, l_.str.9@PAGE
	add	x0, x0, l_.str.9@PAGEOFF
	bl	_printf
	bl	_led_cleanup
	stur	wzr, [x29, #-4]
	b	LBB0_21
LBB0_21:
	ldur	w0, [x29, #-4]
	ldp	x29, x30, [sp, #64]             ; 16-byte Folded Reload
	add	sp, sp, #80
	ret
	.cfi_endproc
                                        ; -- End function
	.p2align	2                               ; -- Begin function led_init
_led_init:                              ; @led_init
	.cfi_startproc
; %bb.0:
	stp	x29, x30, [sp, #-16]!           ; 16-byte Folded Spill
	mov	x29, sp
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	adrp	x0, l_.str.10@PAGE
	add	x0, x0, l_.str.10@PAGEOFF
	bl	_printf
	ldp	x29, x30, [sp], #16             ; 16-byte Folded Reload
	ret
	.cfi_endproc
                                        ; -- End function
	.p2align	2                               ; -- Begin function led_on
_led_on:                                ; @led_on
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #32
	stp	x29, x30, [sp, #16]             ; 16-byte Folded Spill
	add	x29, sp, #16
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	stur	w0, [x29, #-4]
	ldur	w0, [x29, #-4]
	mov	w1, #1                          ; =0x1
	bl	_led_set
	ldp	x29, x30, [sp, #16]             ; 16-byte Folded Reload
	add	sp, sp, #32
	ret
	.cfi_endproc
                                        ; -- End function
	.p2align	2                               ; -- Begin function now_ns
_now_ns:                                ; @now_ns
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #32
	stp	x29, x30, [sp, #16]             ; 16-byte Folded Spill
	add	x29, sp, #16
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	mov	w0, #6                          ; =0x6
	mov	x1, sp
	bl	_clock_gettime
	ldr	x8, [sp]
	mov	x9, #51712                      ; =0xca00
	movk	x9, #15258, lsl #16
	mul	x8, x8, x9
	ldr	x9, [sp, #8]
	add	x0, x8, x9
	ldp	x29, x30, [sp, #16]             ; 16-byte Folded Reload
	add	sp, sp, #32
	ret
	.cfi_endproc
                                        ; -- End function
	.p2align	2                               ; -- Begin function led_off
_led_off:                               ; @led_off
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #32
	stp	x29, x30, [sp, #16]             ; 16-byte Folded Spill
	add	x29, sp, #16
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	stur	w0, [x29, #-4]
	ldur	w0, [x29, #-4]
	mov	w1, #0                          ; =0x0
	bl	_led_set
	ldp	x29, x30, [sp, #16]             ; 16-byte Folded Reload
	add	sp, sp, #32
	ret
	.cfi_endproc
                                        ; -- End function
	.p2align	2                               ; -- Begin function led_cleanup
_led_cleanup:                           ; @led_cleanup
	.cfi_startproc
; %bb.0:
	ret
	.cfi_endproc
                                        ; -- End function
	.p2align	2                               ; -- Begin function led_set
_led_set:                               ; @led_set
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #48
	stp	x29, x30, [sp, #32]             ; 16-byte Folded Spill
	add	x29, sp, #32
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	stur	w0, [x29, #-4]
	stur	w1, [x29, #-8]
	ldursw	x9, [x29, #-4]
	adrp	x8, _led_name@PAGE
	add	x8, x8, _led_name@PAGEOFF
	ldr	x10, [x8, x9, lsl #3]
	ldur	w11, [x29, #-8]
	adrp	x9, l_.str.13@PAGE
	add	x9, x9, l_.str.13@PAGEOFF
	adrp	x8, l_.str.12@PAGE
	add	x8, x8, l_.str.12@PAGEOFF
	subs	w11, w11, #0
	csel	x8, x8, x9, ne
	mov	x9, sp
	str	x10, [x9]
	str	x8, [x9, #8]
	adrp	x0, l_.str.11@PAGE
	add	x0, x0, l_.str.11@PAGEOFF
	bl	_printf
	ldp	x29, x30, [sp, #32]             ; 16-byte Folded Reload
	add	sp, sp, #48
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	_sum                            ; @sum
.zerofill __DATA,__common,_sum,8,3
	.section	__TEXT,__cstring,cstring_literals
l_.str:                                 ; @.str
	.asciz	"\nPlease enter N (100000000): "

l_.str.1:                               ; @.str.1
	.asciz	"%lld"

	.comm	_n,8,3                          ; @n
l_.str.2:                               ; @.str.2
	.asciz	"\nInput is not an integer\n"

l_.str.3:                               ; @.str.3
	.asciz	"\nFor this test, N must be 100000000\n"

l_.str.4:                               ; @.str.4
	.asciz	"\nInput Validated!\n"

l_.str.5:                               ; @.str.5
	.asciz	"n = %lld\n"

l_.str.6:                               ; @.str.6
	.asciz	"\nStarting summation from 1 to %lld\n"

l_.str.7:                               ; @.str.7
	.asciz	"\nFinal sum: %lld\n"

l_.str.8:                               ; @.str.8
	.asciz	"Execution time: %llu ns\n"

l_.str.9:                               ; @.str.9
	.asciz	"Execution time: %.6f ms\n"

l_.str.10:                              ; @.str.10
	.asciz	"[led.h] No built-in LED on this computer. Printing instead.\n"

l_.str.11:                              ; @.str.11
	.asciz	"\n[LED %s %s]\n"

	.section	__DATA,__data
	.p2align	3, 0x0                          ; @led_name
_led_name:
	.quad	l_.str.14
	.quad	l_.str.15

	.section	__TEXT,__cstring,cstring_literals
l_.str.12:                              ; @.str.12
	.asciz	"ON"

l_.str.13:                              ; @.str.13
	.asciz	"OFF"

l_.str.14:                              ; @.str.14
	.asciz	"GREEN"

l_.str.15:                              ; @.str.15
	.asciz	"RED"

.subsections_via_symbols
