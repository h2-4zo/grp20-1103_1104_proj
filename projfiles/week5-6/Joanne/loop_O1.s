	.build_version macos, 26, 0	sdk_version 27, 0
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_main                           ; -- Begin function main
	.p2align	2
_main:                                  ; @main
	.cfi_startproc
; %bb.0:
	sub	sp, sp, #128
	stp	x26, x25, [sp, #48]             ; 16-byte Folded Spill
	stp	x24, x23, [sp, #64]             ; 16-byte Folded Spill
	stp	x22, x21, [sp, #80]             ; 16-byte Folded Spill
	stp	x20, x19, [sp, #96]             ; 16-byte Folded Spill
	stp	x29, x30, [sp, #112]            ; 16-byte Folded Spill
	add	x29, sp, #112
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
	mov	w23, #0                         ; =0x0
Lloh0:
	adrp	x19, l_.str@PAGE
Lloh1:
	add	x19, x19, l_.str@PAGEOFF
Lloh2:
	adrp	x20, l_.str.1@PAGE
Lloh3:
	add	x20, x20, l_.str.1@PAGEOFF
	add	x24, sp, #24
	mov	w25, #57599                     ; =0xe0ff
	movk	w25, #1525, lsl #16
Lloh4:
	adrp	x21, l_str.15@PAGE
Lloh5:
	add	x21, x21, l_str.15@PAGEOFF
Lloh6:
	adrp	x22, l_str.16@PAGE
Lloh7:
	add	x22, x22, l_str.16@PAGEOFF
	b	LBB0_2
LBB0_1:                                 ;   in Loop: Header=BB0_2 Depth=1
	mov	x0, x21
	bl	_puts
	cbnz	w23, LBB0_7
LBB0_2:                                 ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB0_4 Depth 2
	mov	x0, x19
	bl	_printf
	str	x24, [sp]
	mov	x0, x20
	bl	_scanf
	cmp	w0, #1
	b.eq	LBB0_5
; %bb.3:                                ;   in Loop: Header=BB0_2 Depth=1
	mov	x0, x22
	bl	_puts
LBB0_4:                                 ;   Parent Loop BB0_2 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	bl	_getchar
	cmp	w0, #10
	b.ne	LBB0_4
	b	LBB0_2
LBB0_5:                                 ;   in Loop: Header=BB0_2 Depth=1
	ldr	x8, [sp, #24]
	cmp	x8, x25
	b.le	LBB0_1
; %bb.6:                                ;   in Loop: Header=BB0_2 Depth=1
	mov	w23, #1                         ; =0x1
	cbz	w23, LBB0_2
LBB0_7:
Lloh8:
	adrp	x0, l_str@PAGE
Lloh9:
	add	x0, x0, l_str@PAGEOFF
	bl	_puts
	ldr	x8, [sp, #24]
	str	x8, [sp]
Lloh10:
	adrp	x0, l_.str.5@PAGE
Lloh11:
	add	x0, x0, l_.str.5@PAGEOFF
	bl	_printf
Lloh12:
	adrp	x0, l_str.17@PAGE
Lloh13:
	add	x0, x0, l_str.17@PAGEOFF
	bl	_puts
	ldr	x8, [sp, #24]
	str	x8, [sp]
Lloh14:
	adrp	x0, l_.str.6@PAGE
Lloh15:
	add	x0, x0, l_.str.6@PAGEOFF
	bl	_printf
Lloh16:
	adrp	x8, l_.str.11@PAGE
Lloh17:
	add	x8, x8, l_.str.11@PAGEOFF
Lloh18:
	adrp	x19, l_.str.13@PAGE
Lloh19:
	add	x19, x19, l_.str.13@PAGEOFF
	stp	x19, x8, [sp]
Lloh20:
	adrp	x0, l_.str.10@PAGE
Lloh21:
	add	x0, x0, l_.str.10@PAGEOFF
	bl	_printf
	add	x1, sp, #32
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x20, x21, [sp, #32]
	ldr	x8, [sp, #24]
	sub	x9, x8, #1
	sub	x10, x8, #2
	mul	x11, x9, x10
	umulh	x9, x9, x10
	extr	x9, x9, x11, #1
	add	x9, x9, x8, lsl #1
	sub	x9, x9, #1
	cmp	x8, #1
	csel	x22, xzr, x9, lt
	add	x1, sp, #32
	mov	w0, #6                          ; =0x6
	bl	_clock_gettime
	ldp	x23, x24, [sp, #32]
Lloh22:
	adrp	x8, l_.str.12@PAGE
Lloh23:
	add	x8, x8, l_.str.12@PAGEOFF
	stp	x19, x8, [sp]
Lloh24:
	adrp	x0, l_.str.10@PAGE
Lloh25:
	add	x0, x0, l_.str.10@PAGEOFF
	bl	_printf
	str	x22, [sp]
Lloh26:
	adrp	x0, l_.str.7@PAGE
Lloh27:
	add	x0, x0, l_.str.7@PAGEOFF
	bl	_printf
	sub	x8, x23, x20
	mov	w9, #51712                      ; =0xca00
	movk	w9, #15258, lsl #16
	sub	x10, x24, x21
	madd	x8, x8, x9, x10
	scvtf	d0, x8
	mov	x8, #145685290680320            ; =0x848000000000
	movk	x8, #16686, lsl #48
	fmov	d1, x8
	fdiv	d0, d0, d1
	str	d0, [sp]
Lloh28:
	adrp	x0, l_.str.8@PAGE
Lloh29:
	add	x0, x0, l_.str.8@PAGEOFF
	bl	_printf
	mov	w0, #0                          ; =0x0
	ldp	x29, x30, [sp, #112]            ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #96]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             ; 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             ; 16-byte Folded Reload
	add	sp, sp, #128
	ret
	.loh AdrpAdd	Lloh6, Lloh7
	.loh AdrpAdd	Lloh4, Lloh5
	.loh AdrpAdd	Lloh2, Lloh3
	.loh AdrpAdd	Lloh0, Lloh1
	.loh AdrpAdd	Lloh28, Lloh29
	.loh AdrpAdd	Lloh26, Lloh27
	.loh AdrpAdd	Lloh24, Lloh25
	.loh AdrpAdd	Lloh22, Lloh23
	.loh AdrpAdd	Lloh20, Lloh21
	.loh AdrpAdd	Lloh18, Lloh19
	.loh AdrpAdd	Lloh16, Lloh17
	.loh AdrpAdd	Lloh14, Lloh15
	.loh AdrpAdd	Lloh12, Lloh13
	.loh AdrpAdd	Lloh10, Lloh11
	.loh AdrpAdd	Lloh8, Lloh9
	.cfi_endproc
                                        ; -- End function
	.section	__TEXT,__cstring,cstring_literals
l_.str:                                 ; @.str
	.asciz	"\nPlease enter an integer N (100 million and above): "

l_.str.1:                               ; @.str.1
	.asciz	"%lld"

l_.str.5:                               ; @.str.5
	.asciz	"n = %lld\n"

l_.str.6:                               ; @.str.6
	.asciz	"\nTime started to calculate sum of all numbers from 1 to %lld"

l_.str.7:                               ; @.str.7
	.asciz	"\nFinal sum: %lld\n"

l_.str.8:                               ; @.str.8
	.asciz	"Amount of time taken: %.3f ms for calculation\n\n"

l_.str.10:                              ; @.str.10
	.asciz	"\n[LED %s %s]\n"

l_.str.11:                              ; @.str.11
	.asciz	"ON"

l_.str.12:                              ; @.str.12
	.asciz	"OFF"

l_.str.13:                              ; @.str.13
	.asciz	"GREEN"

l_str:                                  ; @str
	.asciz	"\nInput Validated!"

l_str.15:                               ; @str.15
	.asciz	"\ninteger N needs to be at least 100 million (100000000)"

l_str.16:                               ; @str.16
	.asciz	"\nInput is not an integer"

l_str.17:                               ; @str.17
	.asciz	"[led.h] No built-in LED on this computer. Printing instead."

.subsections_via_symbols
