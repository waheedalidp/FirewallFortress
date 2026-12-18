; Firewall Fortress — Phase 02 toolchain smoke test
; COAL Lab CS 226L. Group names/roll numbers to be supplied.
; 8086 real-mode DOS executable, MASM-compatible syntax.
.8086
.MODEL SMALL
.STACK 100h
.DATA
    passMsg DB 'FF_SMOKE_OK', 13, 10, '$'
    failMsg DB 'FF_SMOKE_FAIL', 13, 10, '$'

.CODE
main PROC
    mov ax, @data
    mov ds, ax

    ; Switch to VGA Mode 13h and confirm the BIOS reports it.
    mov ax, 0013h
    int 10h
    mov ah, 0Fh
    int 10h
    cmp al, 13h
    jne failed

    ; Exercise 8086 segment addressing and VGA memory.
    mov ax, 0A000h
    mov es, ax
    xor di, di
    mov BYTE PTR es:[di], 0Ah
    cmp BYTE PTR es:[di], 0Ah
    jne failed

    ; Restore DOS text mode BEFORE printing, then confirm it.
    mov ax, 0003h
    int 10h
    mov ah, 0Fh
    int 10h
    cmp al, 03h
    jne failed

    mov dx, OFFSET passMsg
    mov ah, 09h
    int 21h
    mov ax, 4C00h
    int 21h

failed:
    ; Restore normal screen even on failed graphics checks.
    mov ax, 0003h
    int 10h
    mov dx, OFFSET failMsg
    mov ah, 09h
    int 21h
    mov ax, 4C01h
    int 21h
main ENDP
END main
