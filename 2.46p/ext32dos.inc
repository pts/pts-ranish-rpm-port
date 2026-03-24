;
; ext32dsk.inc	Protected mode DOS file system functions
;

public  open
public  stclose
public  close
public  lseek
public  read
public  write

;----------------------------------------------------------------------
_TEXT 		segment			; 32-bit protected mode code
;----------------------------------------------------------------------

open		proc	near
		enter	0, 0
		;arg	@@path: dword, @@mode: dword
		@@path equ dword ptr [ebp+8]
		@@mode equ dword ptr [ebp+0Ch]

		push	ebx
		push	esi
		push	edi
		
		mov	esi, @@path	; copy path to buffer
		xor	edi, edi
		push	es
		mov_es_gs_offset16 buffer_sel
		cld
@@next_char4:
		lodsb
		stosb
		or	al, al
		jnz	@@next_char4
		pop	es

		test	@@mode, 0200h ; O_TRUNC
		jnz	@@create

		mov	eax, @@mode
		mov	ah, 3Dh  ; open file
		xor	edx, edx ; address of the path
		rm_int	21h
		movzx	eax, ax
		jnc	@@end20
		
		; Error
		
		cmp	eax, 2   ; File not found
		jne	@@error20
		
		test	@@mode, 0100h ; O_CREAT
		jz	@@error20
@@create:
		mov	ah, 3Ch  ; create a new file / truncate existing file 
		xor	ecx, ecx ; normal attributes
		xor	edx, edx ; address of the path
		rm_int	21h
		movzx	eax, ax
		jnc	@@end20
@@error20:
		mov	eax, -1
@@end20:
		pop	edi
		pop	esi
		pop	ebx

		leave
		ret

open		endp

;----------------------------------------------------------------------
stclose		proc	near	; sets file date/time and close file
		enter	0, 0
		;arg	@@fd: dword, @@date: dword, @@time: dword
		@@fd equ dword ptr [ebp+8]
		@@date equ dword ptr [ebp+0Ch]
		@@time equ dword ptr [ebp+10h]

		push	ebx
		push	esi
		push	edi
		
		mov	eax, 5701h	; set file date/time
		mov	ebx, @@fd
		mov	ecx, @@time	; time
		mov	edx, @@date	; date

		rm_int	21h
		
		jmp	stclose_reentry
		
stclose		endp

;----------------------------------------------------------------------

close		proc	near
		enter	0, 0
		;arg	@@fd: dword
		@@fd equ dword ptr [ebp+8]

		push	ebx
		push	esi
		push	edi
stclose_reentry:
		xor	eax, eax
		mov	 ah, 3Eh	; close file
		mov	ebx, @@fd
		
		rm_int	21h
		
		mov	eax, 0

		jnc	@@end16
		
		mov	eax, -1
@@end16:
		pop	edi
		pop	esi
		pop	ebx

		leave
		ret

close		endp

;----------------------------------------------------------------------

;----------------------------------------------------------------------

lseek		proc	near
		enter	0, 0
		;arg	@@fd: dword, @@pos: dword, @@mode: dword
		@@fd equ dword ptr [ebp+8]
		@@pos equ dword ptr [ebp+0Ch]
		@@mode equ dword ptr [ebp+10h]

		push	ebx
		push	esi
		push	edi
		
		mov	eax, @@mode
		mov	 ah, 42h	; lseek
		mov	ebx, @@fd
		mov	ecx, @@pos	; pos in CX:DX
		mov	edx, ecx
		shr	ecx, 16
		
		rm_int	21h
		
		jc	@@error17
		
		shl	edx, 16		; returns pos in DX:AX
		mov	 dx, ax
		mov	eax, edx
		
		jmp	@@end17
@@error17:
		mov	eax, -1
@@end17:
		pop	edi
		pop	esi
		pop	ebx

		leave
		ret
lseek		endp

;----------------------------------------------------------------------

read		proc	near
		enter	4, 0
		;arg	@@fd: dword, @@buf: dword, @@len: dword
		;local	@@read: dword
		@@fd equ dword ptr [ebp+8]
		@@buf equ dword ptr [ebp+0Ch]
		@@len equ dword ptr [ebp+10h]
		@@read equ dword ptr [ebp-4]

		push	ebx
		push	esi
		push	edi
		
		mov	@@read, 0
@@read_more3:
		mov	ah, 3Fh		; read from a file
		mov	ebx, @@fd
		mov	ecx, @@len
		cmp	ecx, 126*512
		jbe	@@num_bytes_ok
		mov	ecx, 126*512
@@num_bytes_ok:
		xor	edx, edx	; beginning of the buffer
		rm_int	21h
		jc	@@error18
		
		movzx	eax, ax
		mov	ecx, eax	; number of bytes read
		xor	esi, esi	; beginning of the buffer
		mov	edi, @@buf
		push	ds
		mov_ds_gs_offset16 buffer_sel
		push	ecx
		shr	ecx, 2
		cld
		rep movsd
		pop	ecx
		and	ecx, 3
		rep movsb
		pop	ds
		mov	@@buf, edi
	
		add	@@read, eax
		sub	@@len, eax
		cmp	eax, 0
		je	@@eof
		cmp	@@len, 0
		jne	@@read_more3
@@eof:
		mov	eax, @@read
		jmp	@@end18
@@error18:
		mov	eax, -1
@@end18:
		pop	edi
		pop	esi
		pop	ebx

		leave
		ret
read		endp

;----------------------------------------------------------------------

write		proc	near
		enter	4, 0
		;arg	@@fd: dword, @@buf: dword, @@len: dword
		;local	@@written: dword
		@@fd equ dword ptr [ebp+8]
		@@buf equ dword ptr [ebp+0Ch]
		@@len equ dword ptr [ebp+10h]
		@@written equ dword ptr [ebp-4]

		push	ebx
		push	esi
		push	edi
		
		mov	@@written, 0
@@write_more3:
		mov	ah, 40h  ; write
		mov	ebx, @@fd
		mov	ecx, @@len
		cmp	ecx, 126*512
		jbe	@@num_bytes_ok3
		mov	ecx, 126*512
@@num_bytes_ok3:
		push	ecx		; number of bytes to write
		mov	esi, @@buf
		xor	edi, edi	; beginning of the buffer
		push	es
		mov_es_gs_offset16 buffer_sel
		push	ecx
		shr	ecx, 2
		cld
		rep movsd
		pop	ecx
		and	ecx, 3
		rep movsb
		pop	es
		mov	@@buf, esi
		pop	ecx
		
		xor	edx, edx ; address of the buffer
		rm_int	21h
		jc	@@error19
		movzx	eax, ax

		add	@@written, eax
		sub	@@len, eax
		cmp	eax, ecx
		jne	@@done19   ; not all bytes were written - disk full
		cmp	@@len, 0
		jne	@@write_more3
@@done19:
		mov	eax, @@written
		jmp	@@end19
@@error19:
		mov	eax, -1
@@end19:
		pop	edi
		pop	esi
		pop	ebx

		leave
		ret
write		endp

;----------------------------------------------------------------------
_TEXT 		ends
;----------------------------------------------------------------------
