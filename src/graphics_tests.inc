; Self-tests for graphics primitives. CF=1 failure.
; Test writes a sentinel outside displayed area but within 64 KiB aperture.
testGraphics PROC NEAR
    mov bl,C_BG
    call gfxClear
    mov ax,0A000h
    mov es,ax
    mov BYTE PTR es:[0],C_BLUE
    mov ax,SEG frameBuffer
    mov es,ax
    mov BYTE PTR es:[64000],66h
    xor ax,ax
    xor dx,dx
    mov bl,C_RED
    call gfxPutPixel
    cmp BYTE PTR es:[0],C_RED
    jne test_fail
    mov ax,319
    mov dx,199
    mov bl,C_GREEN
    call gfxPutPixel
    cmp BYTE PTR es:[63999],C_GREEN
    jne test_fail
    mov ax,320
    xor dx,dx
    call gfxPutPixel
    cmp BYTE PTR es:[320],C_BG
    jne test_fail
    xor ax,ax
    mov dx,200
    call gfxPutPixel
    cmp BYTE PTR es:[64000],66h
    jne test_fail
    FF_RECT 318,198,10,10,C_YELLOW
    cmp BYTE PTR es:[63678],C_YELLOW
    jne test_fail
    cmp BYTE PTR es:[63679],C_YELLOW
    jne test_fail
    cmp BYTE PTR es:[63998],C_YELLOW
    jne test_fail
    cmp BYTE PTR es:[63999],C_YELLOW
    jne test_fail
    cmp BYTE PTR es:[63680],C_BG
    jne test_fail
    cmp BYTE PTR es:[64000],66h
    jne test_fail
    FF_RECT 10,10,0,10,C_WHITE
    cmp BYTE PTR es:[3210],C_BG
    jne test_fail
    FF_SPRITE 4,4,spriteFirewall
    cmp BYTE PTR es:[1284],C_BG
    jne test_fail
    cmp BYTE PTR es:[1286],C_CYAN
    jne test_fail
    FF_SPRITE 318,199,spriteFirewall
    cmp BYTE PTR es:[64000],66h
    jne test_fail
    FF_TEXT 10,20,testText,C_WHITE
    cmp BYTE PTR es:[6410],C_BG
    jne test_fail
    cmp BYTE PTR es:[6411],C_WHITE
    jne test_fail
    cmp BYTE PTR es:[6413],C_WHITE
    jne test_fail
    cmp BYTE PTR es:[6414],C_BG
    jne test_fail
    ; Front buffer stayed unchanged while the complete frame was drawn.
    mov ax,0A000h
    mov es,ax
    cmp BYTE PTR es:[0],C_BLUE
    jne test_fail
    mov BYTE PTR es:[64000],77h
    call gfxPresent
    cmp BYTE PTR es:[0],C_RED
    jne test_fail
    cmp BYTE PTR es:[63999],C_YELLOW
    jne test_fail
    cmp BYTE PTR es:[64000],77h
    jne test_fail
    ; Compare all displayed words, not only landmarks.
    push ds
    mov ax,SEG frameBuffer
    mov ds,ax
    xor si,si
    xor di,di
    mov cx,32000
    cld
    repe cmpsw
    pop ds
    jne test_fail
    clc
    ret
test_fail:
    stc
    ret
testGraphics ENDP
