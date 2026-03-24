;
; ext32cpp.asm - C++ support functions
;
.386p
.MODEL SMALL
IFDEF ??version  ; TASM.
LOCALS
ENDIF

DGROUP	GROUP _DATA, _BSS

_TEXT	segment dword public use32 'CODE'
extrn	fdprintf:near
extrn	exit:near
_TEXT	ends
_DATA	segment dword public use32 'DATA'
_DATA	ends
_BSS	segment dword public use32 'BSS'
_BSS	ends


public	_pure_error_
public  _ftol

;----------------------------------------------------------------------

_DATA		segment

perr		DB 'Error: call to pure virtual function!!!', 13, 10, 0

_DATA		ends
;----------------------------------------------------------------------
_TEXT 		segment			; 32-bit protected mode code
;----------------------------------------------------------------------

_pure_error_	proc	near

		push	offset perr
		push	2  ; stderr
		call	fdprintf
		pop	eax
		pop	eax

		push	1
		call	exit
		pop	eax
		
		ret

_pure_error_	endp

;----------------------------------------------------------------------

public __setargv__
__setargv__	proc	near  ; Needed by WLINK. Not needed by TLINK.
__setargv__	endp

_ftol		proc	near  ; !! Remove unused.
		ret
_ftol		endp

;----------------------------------------------------------------------
_TEXT 		ends
;----------------------------------------------------------------------
		end
