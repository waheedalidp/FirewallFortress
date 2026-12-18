; Cursor coordinate -> AL cell. Cursor is kept in range by input.
cursorToCell PROC NEAR
    push bx
    mov al,cursorY
    mov bl,20
    mul bl
    add al,cursorX
    pop bx
    ret
cursorToCell ENDP

; AL cell -> AX x, DX y in screen pixels. BX preserved.
cellToPixel PROC NEAR
    push bx
    xor ah,ah
    mov bl,20
    div bl
    mov dl,al
    xor dh,dh
    mov al,ah
    xor ah,ah
    shl ax,1
    shl ax,1
    shl ax,1
    shl ax,1
    shl dx,1
    shl dx,1
    shl dx,1
    shl dx,1
    add dx,16
    pop bx
    ret
cellToPixel ENDP

; AL cell A, AH cell B -> AX squared distance in cells.
; Uses 8086 signed multiplication (difference is bounded to +/-19).
cellDist2 PROC NEAR
    push bx
    push cx
    push dx
    push si
    mov cl,ah
    xor ah,ah
    mov bl,20
    div bl
    mov si,ax
    mov al,cl
    xor ah,ah
    div bl
    mov bx,ax
    mov ax,si
    sub al,bl
    cbw
    imul ax
    mov cx,ax
    mov ax,si
    mov al,ah
    sub al,bh
    cbw
    imul ax
    add ax,cx
    pop si
    pop dx
    pop cx
    pop bx
    ret
cellDist2 ENDP
