; Original assembly-only graphics. Cache the static circuitry and road.
; AX,DX location, SI 12x12 or 16x16 art, CX width (square).
artBlit PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push es
    mov bx,ax
    add bx,cx
    cmp bx,320
    ja ab_done
    mov bx,dx
    add bx,cx
    cmp bx,200
    ja ab_done
    mov bp,cx
    mov di,ax
    mov ax,dx
    mov bx,320
    mul bx
    add di,ax
    mov ax,SEG frameBuffer
    mov es,ax
    mov bx,320
    sub bx,bp
    mov dx,bp
ab_row:
    mov cx,bp
ab_pixel:
    lodsb
    or al,al
    jz ab_skip
    mov es:[di],al
ab_skip:
    inc di
    loop ab_pixel
    add di,bx
    dec dx
    jnz ab_row
ab_done:
    pop es
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
artBlit ENDP

; Copy cache to buffer; on first call draw board once and save.
drawBackdrop PROC NEAR
    cmp backdropReady,1
    jne db_create
    push ds
    push es
    mov ax,SEG backdrop
    mov ds,ax
    mov ax,SEG frameBuffer
    mov es,ax
    xor si,si
    xor di,di
    mov cx,32000
    cld
    rep movsw
    pop es
    pop ds
    ret
db_create:
    mov bl,C_BG
    call gfxClear
    mov bp,16
db_v:
    mov ax,bp
    mov dx,16
    mov cx,1
    mov si,160
    mov bl,C_GRID
    call gfxFillRect
    add bp,16
    cmp bp,320
    jb db_v
    mov bp,32
db_h:
    xor ax,ax
    mov dx,bp
    mov cx,320
    mov si,1
    mov bl,C_GRID
    call gfxFillRect
    add bp,16
    cmp bp,176
    jb db_h
    ; Low contrast circuit traces and chip pads in empty tiles.
    xor di,di
db_chip:
    cmp di,200
    jae db_board_components
    mov ax,di
    call cellToPixel
    add ax,2
    add dx,3
    mov cx,8
    mov si,1
    mov bl,16
    call gfxFillRect
    add ax,7
    mov cx,1
    mov si,5
    call gfxFillRect
    add dx,5
    mov cx,3
    mov si,3
    call gfxFillRect
    add di,3
    jmp db_chip
db_board_components:
    mov di,9
db_component_loop:
    cmp di,200
    jae db_path_begin
    mov ax,di
    call cellToPixel
    add ax,2
    add dx,2
    mov si,OFFSET ArtChip
    mov cx,12
    call artBlit
    add di,17
    jmp db_component_loop
db_path_begin:
    xor di,di
db_path:
    cmp di,PATH_LEN
    jae db_branches
    mov al,pathCells[di]
    call cellToPixel
    mov bx,di
    shl bx,1
    mov si,roadArt[bx]
    mov cx,16
    call artBlit
    inc di
    jmp db_path
db_branches:
    mov di,PATH_LEN
db_branch_loop:
    cmp di,PATH_TOTAL
    jae db_cache
    mov al,pathCells[di]
    call cellToPixel
    mov bl,17
    mov cl,routeWave[di]
    cmp cl,wave
    ja db_branch_reserved
    mov bl,C_PATH
db_branch_reserved:
    mov cx,16
    mov si,16
    call gfxFillRect
    add ax,4
    add dx,7
    mov cx,8
    mov si,2
    mov bl,18
    mov ch,routeWave[di]
    cmp ch,wave
    ja db_branch_dim
    mov bl,C_CYAN
db_branch_dim:
    xor ch,ch
    call gfxFillRect
    inc di
    jmp db_branch_loop
db_cache:
    push ds
    push es
    mov ax,SEG backdrop
    mov es,ax
    mov ax,SEG frameBuffer
    mov ds,ax
    xor si,si
    xor di,di
    mov cx,32000
    cld
    rep movsw
    pop es
    pop ds
    mov backdropReady,1
    ret
drawBackdrop ENDP

; SI enemy slot, AX/DX top-left tile with interpolated movement.
; Render interpolation never modifies targeting or wave state.
enemyVisualPixel PROC NEAR
    push bx
    push cx
    push di
    push bp
    xor bx,bx
    mov bl,enemyPos[si]
    mov al,pathCells[bx]
    call cellToPixel
    cmp visualPhase,4
    jae evp_done
    mov di,ax
    mov bp,dx
    xor bx,bx
    mov bl,lastEnemyPos[si]
    cmp bl,PATH_TOTAL
    jae evp_done
    mov al,pathCells[bx]
    call cellToPixel
    ; A real move is exactly 16 pixels. Move four pixels per phase.
    xor bx,bx
    mov bl,visualPhase
    shl bx,1
    shl bx,1
    cmp ax,di
    je evp_y
    ja evp_left
    add ax,bx
    jmp evp_y
evp_left:
    sub ax,bx
evp_y:
    cmp dx,bp
    je evp_done
    ja evp_up
    add dx,bx
    jmp evp_done
evp_up:
    sub dx,bx
evp_done:
    pop bp
    pop di
    pop cx
    pop bx
    ret
enemyVisualPixel ENDP

; DI enemy slot, CX scaled 0..12 health pixels, using full type HP.
enemyBarWidth PROC NEAR
    push ax
    push bx
    push dx
    xor bx,bx
    mov bl,enemyType[di]
    dec bx
    cmp bx,5
    jae ebw_empty
    xor cx,cx
    mov cl,typeHP[bx]
    mov bx,di
    shl bx,1
    cmp enemyMaxHP[bx],0
    je ebw_max_ready
    mov cx,enemyMaxHP[bx]
ebw_max_ready:
    mov ax,enemyHP[bx]
    or ax,ax
    jz ebw_empty
    cmp ax,cx
    jae ebw_full
    mov bx,12
    mul bx
    div cx
    or ax,ax
    jnz ebw_value
    inc ax
ebw_value:
    mov cx,ax
    jmp ebw_done
ebw_full:
    mov cx,12
    jmp ebw_done
ebw_empty:
    xor cx,cx
ebw_done:
    pop dx
    pop bx
    pop ax
    ret
enemyBarWidth ENDP

; Animation clock. A lagged emulator skips visual subframes rather than
; trying to catch up. Pause and build phase never call it.
visualDue PROC NEAR
    push ax
    push cx
    push dx
    xor ah,ah
    int 1Ah
    cmp dx,visualClock
    je vd_no
    mov visualClock,dx
    cmp visualPhase,4
    jae vd_no
    inc visualPhase
    stc
    jmp vd_done
vd_no:
    clc
vd_done:
    pop dx
    pop cx
    pop ax
    ret
visualDue ENDP

ageEffects PROC NEAR
    push bx
    xor bx,bx
ae_reward:
    mov hitLife[bx],0
    cmp rewardLife[bx],0
    je ae_reward_next
    dec rewardLife[bx]
ae_reward_next:
    inc bx
    cmp bx,ENEMY_MAX
    jb ae_reward
    xor bx,bx
ae_place:
    cmp placedLife[bx],0
    je ae_place_next
    dec placedLife[bx]
ae_place_next:
    inc bx
    cmp bx,DEF_MAX
    jb ae_place
    pop bx
    ret
ageEffects ENDP

drawRewards PROC NEAR
    xor di,di
drw_loop:
    cmp di,ENEMY_MAX
    jae drw_done
    cmp rewardLife[di],0
    je drw_next
    mov al,rewardCell[di]
    call cellToPixel
    push ax
    push dx
    add ax,6
    add dx,6
    mov cx,5
    mov si,1
    mov bl,C_YELLOW
    call gfxFillRect
    add ax,2
    sub dx,2
    mov cx,1
    mov si,5
    call gfxFillRect
    pop dx
    pop ax
    cmp ax,278
    jbe drw_x
    mov ax,278
drw_x:
    sub dx,8
    cmp rewardLife[di],1
    jne drw_y
    sub dx,4
drw_y:
    cmp dx,16
    jae drw_text
    mov dx,16
drw_text:
    push ax
    mov bx,di
    shl bx,1
    mov ax,rewardAmount[bx]
    call formatWord
    mov al,numberBuf[2]
    mov rewardText[1],al
    mov al,numberBuf[3]
    mov rewardText[2],al
    mov al,numberBuf[4]
    mov rewardText[3],al
    pop ax
    mov si,OFFSET rewardText
    mov bl,C_GREEN
    call gfxText
drw_next:
    inc di
    jmp drw_loop
drw_done:
    ret
drawRewards ENDP

; Dotted circular range overlay at cursor, clipped per pixel.
drawRangeCircle PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    call cursorToCell
    call cellToPixel
    add ax,8
    add dx,8
    mov ringX,ax
    mov ringY,dx
    xor bx,bx
    mov bl,selected
    dec bx
    cmp bx,5
    jae drc_done
    mov al,ringRadius[bx]
    mov ringR,al
    xor si,si
drc_loop:
    mov al,ringR
    imul ringCos[si]
    mov cl,6
    sar ax,cl
    add ax,ringX
    mov di,ax
    mov al,ringR
    imul ringSin[si]
    sar ax,cl
    add ax,ringY
    mov dx,ax
    mov ax,di
    cmp dx,16
    jb drc_next
    cmp dx,176
    jae drc_next
    mov bl,18
    call gfxPutPixel
drc_next:
    inc si
    cmp si,32
    jb drc_loop
drc_done:
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
drawRangeCircle ENDP

; Short floating damage readout, only when the enemy is still alive.
drawHitValue PROC NEAR
    cmp hitLife[di],0
    je dhv_done
    push ax
    push bx
    push cx
    push dx
    push si
    push ax
    xor ax,ax
    mov al,hitDamage[di]
    call formatWord
    mov al,numberBuf[3]
    mov hitText[1],al
    mov al,numberBuf[4]
    mov hitText[2],al
    pop ax
    cmp ax,302
    jbe dhv_x
    mov ax,302
dhv_x:
    sub dx,8
    cmp dx,16
    jae dhv_y
    mov dx,16
dhv_y:
    mov bl,C_YELLOW
    mov si,OFFSET hitText
    call gfxText
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
dhv_done:
    ret
drawHitValue ENDP

; Animate placement in planning mode. Never advance the game simulation.
buildVisualDue PROC NEAR
    push ax
    push bx
    push cx
    push dx
    xor ah,ah
    int 1Ah
    cmp dx,visualClock
    je bvd_no
    mov visualClock,dx
    xor bx,bx
    xor cx,cx
bvd_loop:
    cmp placedLife[bx],0
    je bvd_next
    dec placedLife[bx]
    inc cx
bvd_next:
    inc bx
    cmp bx,DEF_MAX
    jb bvd_loop
    or cx,cx
    jz bvd_no
    stc
    jmp bvd_done
bvd_no:
    clc
bvd_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
buildVisualDue ENDP

; Short rotating IPS muzzle and cyan pulse move along the real attack line.
; AX/DX = tower center, CX/SI = actual target center. Purely visual.
drawIPSAnimation PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    mov aimX,ax
    mov aimY,dx
    sub cx,ax
    sub si,dx
    mov aimDX,cx
    mov aimDY,si
    ; Make barrel end 4 pixels toward the dominant target direction.
    mov di,cx
    or di,di
    jns dia_absx
    neg di
dia_absx:
    mov bp,si
    or bp,bp
    jns dia_absy
    neg bp
dia_absy:
    cmp di,bp
    jae dia_scale
    mov di,bp
dia_scale:
    or di,di
    jz dia_done
    mov ax,aimDX
    shl ax,1
    shl ax,1
    cwd
    idiv di
    add ax,aimX
    mov cx,ax
    mov ax,aimDY
    shl ax,1
    shl ax,1
    cwd
    idiv di
    add ax,aimY
    mov si,ax
    mov ax,aimX
    mov dx,aimY
    mov bl,C_WHITE
    mov lineStyle,0
    call gfxLine
    ; Projectile trail point from 1/4 to 4/4 of actual attack distance.
    xor bx,bx
    mov bl,visualPhase
    inc bx
    cmp bx,4
    jbe dia_phase
    mov bx,4
dia_phase:
    mov ax,aimDX
    imul bx
    sar ax,1
    sar ax,1
    add ax,aimX
    mov di,ax
    mov ax,aimDY
    imul bx
    sar ax,1
    sar ax,1
    add ax,aimY
    mov dx,ax
    mov ax,di
    mov bl,C_WHITE
    call gfxPutPixel
dia_done:
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
drawIPSAnimation ENDP
