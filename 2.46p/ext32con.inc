;
; ext32con.inc	Protected mode keyboard, cursor, and direct video functions
;

public	delay
public	kb_hit
public	get_key
public	put_key
public	move_cursor
public	save_cursor

public	write_string
public	write_block

public	save_window
public	load_window
public	clear_window
public	border_window
public	WriteString

;----------------------------------------------------------------------
_TEXT 		segment			; 32-bit protected mode code
;----------------------------------------------------------------------

delay		proc	near
		enter	0, 0
		;arg	@@t: dword
		@@t equ dword ptr [ebp+8]
		
		mov	ah, 86h		; wait
		mov	edx, @@t
		imul	edx, 976	; timer granularity is 976 microseconds
		mov	ecx, edx
		shr	ecx, 16
		rm_int	15h		; cx:dx is wait time in microseconds

		leave
		ret

delay		endp

;----------------------------------------------------------------------

kb_hit		proc	near

		push	ebx
		push	esi
		push	edi

		mov	ah, 01h			; get keyboard status
		rm_int	16h
		jz	@@no_key
		movzx	eax, ax
		cmp	al, 0
		je	@@end2
		mov	ah, 0
		jmp	@@end2
@@no_key:
		xor	eax, eax
@@end2:
		pop	edi
		pop	esi
		pop	ebx

		ret
kb_hit		endp

;----------------------------------------------------------------------
get_key		proc	near

		push	ebx
		push	esi
		push	edi

		gs_sgroup cmp, detected_os, 0  ; Is it a bare system?
		jne	@@get_key_int21	; No, there is DOS or Windows.
@@get_key:
		mov	ah, 00h			; keyboard read
		rm_int	16h
		movzx	eax, ax
		cmp	al, 0
		je	@@end3
		mov	ah, 0
		jmp	@@end3

@@get_key_int21:		; Reading keyboard via DOS call will not hog
		mov	ah, 07h	; CPU cycles, when we run under Windows
		rm_int	21h
		movzx	eax, al
		cmp	al, 0
		jne	@@end3
		mov	ah, 07h
		rm_int	21h
		mov	ah, al
		mov	al, 0
		movzx	eax, ax
@@end3:
		pop	edi
		pop	esi
		pop	ebx

		ret
get_key		endp

;----------------------------------------------------------------------

put_key		proc	near
		enter	0, 0
		;arg	@@k: dword
		@@k equ dword ptr [ebp+8]

		push	ebx
		push	esi
		push	edi

		mov	ah, 05h			; put key in keyb buffer
		mov	ecx, @@k

		rm_int	16h
		
		movzx	eax, ax

		pop	edi
		pop	esi
		pop	ebx

		leave
		ret

put_key		endp

;----------------------------------------------------------------------

move_cursor	proc	near
		enter	0, 0
		;arg	@@x: dword, @@y: dword
		@@x equ dword ptr [ebp+8]
		@@y equ dword ptr [ebp+0Ch]
		
		push	ebx
		push	esi
		push	edi

		mov	ah, 02h			; set cursor position
		mov	bh, 00h
		mov	dl, byte ptr @@x
		mov	dh, byte ptr @@y
		sub	dx, 0101h

		rm_int	10h

		pop	edi
		pop	esi
		pop	ebx

		leave
		ret

move_cursor	endp

;----------------------------------------------------------------------

save_cursor	proc	near
		enter	0, 0
		;arg	@@px: dword, @@py: dword
		@@px equ dword ptr [ebp+8]
		@@py equ dword ptr [ebp+0Ch]
		
		push	ebx
		push	esi
		push	edi

		mov	ah, 03h			; get cursor position
		mov	bh, 00h

		rm_int	10h
		
		mov	esi, @@px
		movzx	eax, dl
		inc	eax
		mov	[esi], eax

		mov	esi, @@py
		movzx	eax, dh
		inc	eax
		mov	[esi], eax

		pop	edi
		pop	esi
		pop	ebx

		leave
		ret

save_cursor	endp

;----------------------------------------------------------------------

write_string	proc	near
		enter	0, 0
		;arg	@@attr: dword, @@x: dword, @@y: dword, @@s:dword
		@@attr equ dword ptr [ebp+8]
		@@x equ dword ptr [ebp+0Ch]
		@@y equ dword ptr [ebp+10h]
		@@s equ dword ptr [ebp+14h]

		push	esi
		push	edi

		mov	ah, byte ptr @@attr
		mov	esi, @@s
		mov	edi, @@y
		dec	edi
		imul	edi, 80		; chars per row
		add	edi, @@x
		dec	edi
		shl	edi, 1		; two bytes per char

		push	es
		mov_es_gs_offset16 video_sel
		cld
		jmp	@@read2
@@write2:
    		cmp	edi, 4000	; max screen length 
		ja	@@exit2
		stosw
@@read2:
		lodsb
		cmp	al, 0
		jne	@@write2
@@exit2:
		pop	es

		pop	edi
		pop	esi

		leave
		ret

write_string	endp

WriteString	proc	near
		enter	0, 0
		;arg	@@attr: dword, @@x: dword, @@y: dword, @@s:dword, @@n:dword
		@@attr equ dword ptr [ebp+8]
		@@x equ dword ptr [ebp+0Ch]
		@@y equ dword ptr [ebp+10h]
		@@s equ dword ptr [ebp+14h]
		@@n equ dword ptr [ebp+18h]

		push	esi
		push	edi
		push	ecx
		
		mov ecx, @@n
		mov	ah, byte ptr @@attr
		mov	esi, @@s
		mov	edi, @@y
		dec	edi
		imul	edi, 80		; chars per row
		add	edi, @@x
		dec	edi
		shl	edi, 1		; two bytes per char

		push	es
		mov_es_gs_offset16 video_sel
		cld
		jmp	@@read3
@@write3:
		cmp	edi, 4000	; max screen length
		ja	@@exit3
		stosw
@@read3:
		jecxz @@exit3
		dec ecx
		lodsb
		cmp	al, 0
		jne	@@write3
@@exit3:
		pop	es

		pop ecx
		pop	edi
		pop	esi

		leave
		ret

WriteString	endp

;----------------------------------------------------------------------

write_block	proc	near
		enter	0, 0
		;arg	@@attr: dword, @@x: dword, @@y: dword, @@s:dword
		@@attr equ dword ptr [ebp+8]
		@@x equ dword ptr [ebp+0Ch]
		@@y equ dword ptr [ebp+10h]
		@@s equ dword ptr [ebp+14h]

		push	es
		push	esi
		push	edi

		cld
		mov_es_gs_offset16 video_sel
		mov	ah, byte ptr @@attr
		mov	esi, @@s
@@next_row:
		mov	edi, @@y
		dec	edi
		imul	edi, 80		; chars per row
		add	edi, @@x
		dec	edi
		shl	edi, 1		; two bytes per char

		jmp	@@read4
@@write4:
    		cmp	edi, 4000	; max screen length 
		ja	@@exit4
		stosw
@@read4:
		lodsb
		cmp	al, 0
		je	@@exit4
		cmp	al, 13		; '\r' - ignoring it
		je	@@read4
		cmp	al, 10		; '\n' - go to the new line
		jne	@@write4
		inc	@@y
		jmp	@@next_row
@@exit4:
		pop	edi
		pop	esi
		pop	es

		leave
		ret

write_block	endp

;----------------------------------------------------------------------

save_window	proc	near
		enter	0, 0
		;arg		@@x: dword, @@y: dword, @@w: dword, @@h: dword, @@buf:dword
		@@x equ dword ptr [ebp+8]
		@@y equ dword ptr [ebp+0Ch]
		@@w equ dword ptr [ebp+10h]
		@@h equ dword ptr [ebp+14h]
		@@buf equ dword ptr [ebp+18h]

		push	ds
		push	esi
		push	edi

		cld
		mov	edi, @@buf
		mov	esi, @@y
		dec	esi
		imul	esi, 80		; chars per row
		add	esi, @@x
		dec	esi
		shl	esi, 1		; two bytes per char
		push	ds
		pop	es
		mov_ds_gs_offset16 video_sel
		
		mov	ecx, @@h
@@next_row2:
		push	ecx
		mov	ecx, @@w
		rep movsw
		add	esi, 160	; Advance to the next row
		sub	esi, @@w
		sub	esi, @@w
		pop	ecx

		loop	@@next_row2

		pop	edi
		pop	esi
		pop	ds

		leave
		ret

save_window	endp

;----------------------------------------------------------------------

load_window	proc	near
		enter	0, 0
		;arg		@@x: dword, @@y: dword, @@w: dword, @@h: dword, @@buf:dword
		@@x equ dword ptr [ebp+8]
		@@y equ dword ptr [ebp+0Ch]
		@@w equ dword ptr [ebp+10h]
		@@h equ dword ptr [ebp+14h]
		@@buf equ dword ptr [ebp+18h]

		push	es
		push	esi
		push	edi

		cld
		mov	esi, @@buf
		mov	edi, @@y
		dec	edi
		imul	edi, 80		; chars per row
		add	edi, @@x
		dec	edi
		shl	edi, 1		; two bytes per char
		mov_es_gs_offset16 video_sel
		
		mov	ecx, @@h
@@next_row3:
		push	ecx
		mov	ecx, @@w
		rep movsw
		add	edi, 160	; Advance to the next row
		sub	edi, @@w
		sub	edi, @@w
		pop	ecx

		loop	@@next_row3

		pop	edi
		pop	esi
		pop	es

		leave
		ret

load_window	endp

;----------------------------------------------------------------------

clear_window	proc	near
		enter	0, 0
		;arg	@@attr:dword, @@x: dword, @@y: dword, @@w: dword, @@h: dword
		@@attr equ dword ptr [ebp+8]
		@@x equ dword ptr [ebp+0Ch]
		@@y equ dword ptr [ebp+10h]
		@@w equ dword ptr [ebp+14h]
		@@h equ dword ptr [ebp+18h]

		push	es
		push	esi
		push	edi

		cld
		mov	edi, @@y
		dec	edi
		imul	edi, 80		; chars per row
		add	edi, @@x
		dec	edi
		shl	edi, 1		; two bytes per char
		mov_es_gs_offset16 video_sel
		
		mov	al, ' '
		mov	ah, byte ptr @@attr

		mov	ecx, @@h
@@next_row4:
		push	ecx
		mov	ecx, @@w
		rep stosw
		add	edi, 160	; Advance to the next row
		sub	edi, @@w
		sub	edi, @@w
		pop	ecx

		loop	@@next_row4

		pop	edi
		pop	esi
		pop	es

		leave
		ret

clear_window	endp

;----------------------------------------------------------------------

border_window	proc	near	; Min window w=3, h=1
		enter	0, 0
		;arg	@@attr:dword, @@x: dword, @@y: dword, @@w: dword, @@h: dword, @@b: dword
		@@attr equ dword ptr [ebp+8]
		@@x equ dword ptr [ebp+0Ch]
		@@y equ dword ptr [ebp+10h]
		@@w equ dword ptr [ebp+14h]
		@@h equ dword ptr [ebp+18h]
		@@b equ dword ptr [ebp+1ch]

		push	es
		push	esi
		push	edi

		cld
		mov	esi, @@b
		mov	edi, @@y
		dec	edi
		imul	edi, 80		; chars per row
		add	edi, @@x
		dec	edi
		shl	edi, 1		; two bytes per char
		mov_es_gs_offset16 video_sel
		
		mov	ah, byte ptr @@attr
@@upper_row:
		lodsb			; Upper row - left corner
		stosw
		mov	ecx, @@w
		sub	ecx, 2
		lodsb			; Upper row - middle char
		rep stosw
		lodsb			; Upper row - right corner
		stosw

		add	edi, 160	; Advance to the next row
		sub	edi, @@w
		sub	edi, @@w
		
		mov	ecx, @@h
		cmp	ecx, 1
		jbe	@@end5
		sub	ecx, 2
		jz	@@bottom_row
@@middle_rows:
@@next_row5:
		push	ecx
		lodsb			; Left side
		stosw
		mov	ecx, @@w
		sub	ecx, 2
		lodsb			; Filling char
		rep stosw
		lodsb			; Right side
		stosw
		add	edi, 160	; Advance to the next row
		sub	edi, @@w
		sub	edi, @@w
		sub	esi, 3		; Repeat same characters
		pop	ecx

		loop	@@next_row5

		add	esi, 3
@@bottom_row:
		lodsb			; Bottom row - left corner
		stosw
		mov	ecx, @@w
		sub	ecx, 2
		lodsb			; Bottom row - middle char
		rep stosw
		lodsb			; Bottom row - right corner
		stosw
@@end5:
		pop	edi
		pop	esi
		pop	es

		leave
		ret

border_window	endp

;----------------------------------------------------------------------
_TEXT 		ends
;----------------------------------------------------------------------
