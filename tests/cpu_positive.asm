; Positive control: a minimal valid 8086 program.
.8086
.MODEL SMALL
.STACK 100h
.CODE
main PROC
    nop
    mov ax,4C00h
    int 21h
main ENDP
END main
