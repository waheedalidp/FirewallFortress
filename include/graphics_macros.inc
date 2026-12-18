; Convenience macros for fixed demo layout. Registers are scratch.
FF_RECT MACRO xpos,ypos,wide,tall,color
    mov ax,xpos
    mov dx,ypos
    mov cx,wide
    mov si,tall
    mov bl,color
    call gfxFillRect
ENDM
FF_TEXT MACRO xpos,ypos,labelName,color
    mov ax,xpos
    mov dx,ypos
    mov si,OFFSET labelName
    mov bl,color
    call gfxText
ENDM
FF_SPRITE MACRO xpos,ypos,labelName
    mov ax,xpos
    mov dx,ypos
    mov si,OFFSET labelName
    call gfxSprite8
ENDM
