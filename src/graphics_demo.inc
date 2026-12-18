; Static design preview only. No gameplay behavior in Phase 03.
drawDemo PROC NEAR
    mov bl,C_BG
    call gfxClear
    FF_RECT 0,0,320,15,C_NAVY
    FF_RECT 0,15,320,1,C_CYAN
    FF_TEXT 4,4,demoScore,C_CYAN
    FF_TEXT 91,4,demoHP,C_WHITE
    FF_RECT 119,3,54,9,C_GRAY
    FF_RECT 120,4,42,7,C_GREEN
    FF_TEXT 180,4,demoWave,C_CYAN
    FF_TEXT 266,4,demoCredit,C_YELLOW
    ; Draw the conceptual 20x10 grid.
    mov bp,16
demo_vertical:
    mov ax,bp
    mov dx,16
    mov cx,1
    mov si,160
    mov bl,C_GRID
    call gfxFillRect
    add bp,16
    cmp bp,320
    jb demo_vertical
    mov bp,32
demo_horizontal:
    xor ax,ax
    mov dx,bp
    mov cx,320
    mov si,1
    mov bl,C_GRID
    call gfxFillRect
    add bp,16
    cmp bp,176
    jb demo_horizontal
    ; Winding path, not the Phase 05 gameplay path yet.
    FF_RECT 0,32,112,16,C_PATH
    FF_RECT 96,32,16,80,C_PATH
    FF_RECT 32,96,80,16,C_PATH
    FF_RECT 32,96,16,64,C_PATH
    FF_RECT 32,144,192,16,C_PATH
    FF_RECT 208,64,16,96,C_PATH
    FF_RECT 208,64,112,16,C_PATH
    ; Original small sprite previews.
    FF_SPRITE 52,36,spriteVirus
    FF_SPRITE 100,84,spriteWorm
    FF_SPRITE 164,148,spriteTrojan
    FF_SPRITE 52,68,spriteFirewall
    FF_SPRITE 116,100,spriteAntivirus
    FF_SPRITE 180,116,spriteIPS
    FF_RECT 52,33,9,2,C_GREEN
    FF_RECT 100,81,8,2,C_GREEN
    FF_RECT 164,145,5,2,C_YELLOW
    ; Server icon and yellow cursor outline.
    FF_RECT 289,57,27,30,C_DARKGREEN
    FF_RECT 291,59,23,7,C_GREEN
    FF_RECT 291,68,23,7,C_GREEN
    FF_RECT 291,77,23,7,C_GREEN
    FF_RECT 294,61,17,3,C_DARKGREEN
    FF_RECT 294,70,17,3,C_DARKGREEN
    FF_RECT 294,79,17,3,C_DARKGREEN
    FF_RECT 145,81,14,1,C_YELLOW
    FF_RECT 145,94,14,1,C_YELLOW
    FF_RECT 145,81,1,14,C_YELLOW
    FF_RECT 158,81,1,14,C_YELLOW
    FF_RECT 0,176,320,24,C_NAVY
    FF_RECT 0,176,320,1,C_CYAN
    FF_RECT 3,179,102,10,C_GRID
    FF_RECT 109,179,102,10,C_GRID
    FF_RECT 215,179,102,10,C_GRID
    FF_TEXT 7,181,demoFW,C_YELLOW
    FF_TEXT 113,181,demoAV,C_GREEN
    FF_TEXT 219,181,demoIPS,C_CYAN
    FF_TEXT 4,192,demoFooter,C_GRAY
    ret
drawDemo ENDP
