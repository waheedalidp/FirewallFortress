; Negative control: PUSHA is an 80186+ instruction and must be rejected.
.8086
.MODEL SMALL
.STACK 100h
.CODE
main PROC
    pusha
    mov ax,4C00h
    int 21h
main ENDP
END main
