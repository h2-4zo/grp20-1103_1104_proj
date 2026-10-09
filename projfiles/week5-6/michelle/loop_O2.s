	.build_version macos, 26, 0	sdk_version 27, 0
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_main                           ; -- Begin function main
	.p2align	2
_main:                                  ; @main
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #96
	stp	x24, x23, [sp, #32]             ; 16-byte Folded Spill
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
	.cfi_offset w23, -56
	.cfi_offset w24, -64
Lloh0:
	adrp	x19, l_.str@PAGE
Lloh1:
	add	x19, x19, l_.str@PAGEOFF
Lloh2:
	adrp	x23, _n@GOTPAGE
Lloh3:
	ldr	x23, [x23, _n@GOTPAGEOFF]
Lloh4:
	adrp	x20, l_.str.1@PAGE
Lloh5:
	add	x20, x20, l_.str.1@PAGEOFF
	mov	w24, #57600                     ; =0xe100
	movk	w24, #1525, lsl #16
Lloh6:
	adrp	x21, l_str.16@PAGE
Lloh7:
	add	x21, x21, l_str.16@PAGEOFF
Lloh8:
	adrp	x22, l_str.17@PAGE
Lloh9:
	add	x22, x22, l_str.17@PAGEOFF
LBB0_1:                                 ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB0_5 Depth 2
	mov	x0, x19
	bl	_printf
	str	x23, [sp]
	mov	x0, x20
	bl	_scanf
	cmp	w0, #1
	b.ne	LBB0_4
; %bb.2:                                ;   in Loop: Header=BB0_1 Depth=1
	ldr	x8, [x23]
	cmp	x8, x24
	b.eq	LBB0_9
; %bb.3:                                ;   in Loop: Header=BB0_1 Depth=1
	mov	x0, x21
	bl	_puts
	b	LBB0_1
LBB0_4:                                 ;   in Loop: Header=BB0_1 Depth=1
	mov	x0, x22
	bl	_puts
LBB0_5:                                 ;   Parent Loop BB0_1 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	bl	_getchar
	cmn	w0, #1
	b.eq	LBB0_7
; %bb.6:                                ;   in Loop: Header=BB0_5 Depth=2
	cmp	w0, #10
	b.ne	LBB0_5
	b	LBB0_1
LBB0_7:
	mov	w0, #1                          ; =0x1
LBB0_8:
	ldp	x29, x30, [sp, #80]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #64]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             ; 16-byte Folded Reload
	add	sp, sp, #96
	ret
LBB0_9:
Lloh10:
	adrp	x0, l_str@PAGE
Lloh11:
	add	x0, x0, l_str@PAGEOFF
	bl	_puts
	ldr	x8, [x23]
	str	x8, [sp]
Lloh12:
	adrp	x0, l_.str.5@PAGE
Lloh13:
	add	x0, x0, l_.str.5@PAGEOFF
	bl	_printf
Lloh14:
	adrp	x0, l_str.18@PAGE
Lloh15:
	add	x0, x0, l_str.18@PAGEOFF
	bl	_puts
	ldr	x8, [x23]
	str	x8, [sp]
Lloh16:
	adrp	x0, l_.str.6@PAGE
Lloh17:
	add	x0, x0, l_.str.6@PAGEOFF
	bl	_printf
Lloh18:
	adrp	x8, l_.str.12@PAGE
Lloh19:
	add	x8, x8, l_.str.12@PAGEOFF
Lloh20:
	adrp	x20, l_.str.14@PAGE
Lloh21:
	add	x20, x20, l_.str.14@PAGEOFF
	stp	x20, x8, [sp]
Lloh22:
	adrp	x0, l_.str.11@PAGE
Lloh23:
	add	x0, x0, l_.str.11@PAGEOFF
	bl	_printf
	add	x1, sp, #16
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x21, x19, [sp, #16]
	ldr	x8, [x23]
	adrp	x22, _sum@PAGE
	subs	x9, x8, #1
	b.lt	LBB0_11
; %bb.10:
	ldr	x10, [x22, _sum@PAGEOFF]
	add	x10, x10, x8, lsl #1
	sub	x8, x8, #2
	mul	x11, x9, x8
	umulh	x8, x9, x8
	extr	x8, x8, x11, #1
	add	x8, x10, x8
	sub	x8, x8, #1
	str	x8, [x22, _sum@PAGEOFF]
LBB0_11:
	add	x1, sp, #16
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x23, x24, [sp, #16]
Lloh24:
	adrp	x8, l_.str.13@PAGE
Lloh25:
	add	x8, x8, l_.str.13@PAGEOFF
	stp	x20, x8, [sp]
Lloh26:
	adrp	x0, l_.str.11@PAGE
Lloh27:
	add	x0, x0, l_.str.11@PAGEOFF
	bl	_printf
	ldr	x8, [x22, _sum@PAGEOFF]
	str	x8, [sp]
Lloh28:
	adrp	x0, l_.str.7@PAGE
Lloh29:
	add	x0, x0, l_.str.7@PAGEOFF
	bl	_printf
	sub	x8, x23, x21
	mov	w9, #51712                      ; =0xca00
	movk	w9, #15258, lsl #16
	sub	x10, x24, x19
	madd	x19, x8, x9, x10
	str	x19, [sp]
Lloh30:
	adrp	x0, l_.str.8@PAGE
Lloh31:
	add	x0, x0, l_.str.8@PAGEOFF
	bl	_printf
	ucvtf	d0, x19
	mov	x8, #145685290680320            ; =0x848000000000
	movk	x8, #16686, lsl #48
	fmov	d1, x8
	fdiv	d0, d0, d1
	str	d0, [sp]
Lloh32:
	adrp	x0, l_.str.9@PAGE
Lloh33:
	add	x0, x0, l_.str.9@PAGEOFF
	bl	_printf
	mov	w0, #0                          ; =0x0
	b	LBB0_8
	.loh AdrpAdd	Lloh8, Lloh9
	.loh AdrpAdd	Lloh6, Lloh7
	.loh AdrpAdd	Lloh4, Lloh5
	.loh AdrpLdrGot	Lloh2, Lloh3
	.loh AdrpAdd	Lloh0, Lloh1
	.loh AdrpAdd	Lloh22, Lloh23
	.loh AdrpAdd	Lloh20, Lloh21
	.loh AdrpAdd	Lloh18, Lloh19
	.loh AdrpAdd	Lloh16, Lloh17
	.loh AdrpAdd	Lloh14, Lloh15
	.loh AdrpAdd	Lloh12, Lloh13
	.loh AdrpAdd	Lloh10, Lloh11
	.loh AdrpAdd	Lloh32, Lloh33
	.loh AdrpAdd	Lloh30, Lloh31
	.loh AdrpAdd	Lloh28, Lloh29
	.loh AdrpAdd	Lloh26, Lloh27
	.loh AdrpAdd	Lloh24, Lloh25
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

l_.str.11:                              ; @.str.11
	.asciz	"\n[LED %s %s]\n"

l_.str.12:                              ; @.str.12
	.asciz	"ON"

l_.str.13:                              ; @.str.13
	.asciz	"OFF"

l_.str.14:                              ; @.str.14
	.asciz	"GREEN"

l_str:                                  ; @str
	.asciz	"\nInput Validated!"

l_str.16:                               ; @str.16
	.asciz	"\nFor this test, N must be 100000000"

l_str.17:                               ; @str.17
	.asciz	"\nInput is not an integer"

l_str.18:                               ; @str.18
	.asciz	"[led.h] No built-in LED on this computer. Printing instead."

.subsections_via_symbols
