; AL returns 1-based nearest eligible route index, CF=1 if none.
; DI is tower cell; preserves other caller registers. Exclude entry and server.
findGate PROC NEAR
    push bx
    push cx
    push dx
    push si
    push bp
    mov bp,10
    xor dx,dx
    mov si,1
fg_loop:
    cmp si,PATH_TOTAL
    jae fg_done
    cmp si,PATH_LEN-1
    je fg_next
    cmp si,40
    je fg_next
    cmp si,46
    je fg_next
    mov al,routeWave[si]
    cmp al,wave
    ja fg_next
    mov ax,di
    mov ah,pathCells[si]
    call cellDist2
    cmp ax,bp
    jae fg_next
    mov bp,ax
    mov dx,si
    inc dx
fg_next:
    inc si
    jmp fg_loop
fg_done:
    mov ax,dx
    or al,al
    jz fg_fail
    clc
    jmp fg_return
fg_fail:
    stc
fg_return:
    pop bp
    pop si
    pop dx
    pop cx
    pop bx
    ret
findGate ENDP

; AL = base movement wait, SI enemy index. A gate adds one delay tick,
; upgraded gate adds two. Overlapping gates do not stack with each other.
; This applies once per actual crossing, not while an enemy waits on a cell.
applyGateDelay PROC NEAR
    push bx
    push cx
    push dx
    mov dl,enemyPos[si]
    inc dl
    xor bx,bx
    xor ch,ch
agd_loop:
    cmp bx,DEF_MAX
    jae agd_done
    cmp defType[bx],1
    jne agd_next
    cmp defGate[bx],dl
    jne agd_next
    cmp defLevel[bx],ch
    jbe agd_next
    mov ch,defLevel[bx]
agd_next:
    inc bx
    jmp agd_loop
agd_done:
    add al,ch
    cmp ch,0
    je agd_no_reward
    test enemySupport[si],1
    jnz agd_no_reward
    or enemySupport[si],1
    push ax
    mov ax,5
    call addCredits
    pop ax
agd_no_reward:
    pop dx
    pop cx
    pop bx
    ret
applyGateDelay ENDP

; Draw gate crossbars perpendicular to the direction of entry.
drawAllGates PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    xor di,di
dag_loop:
    cmp di,DEF_MAX
    jae dag_done
    cmp defType[di],1
    jne dag_next
    xor bx,bx
    mov bl,defGate[di]
    cmp bl,2
    jb dag_next
    cmp bl,PATH_TOTAL+1
    jae dag_next
    dec bx
    mov al,pathCells[bx]
    mov cl,al
    sub cl,pathCells[bx-1]
    call cellToPixel
    cmp cl,1
    je dag_vertical
    cmp cl,0FFh
    je dag_vertical
    ; Entry is vertical: horizontal gate.
    add ax,1
    add dx,7
    mov cx,14
    mov si,3
    mov bl,C_ORANGE
    call gfxFillRect
    inc dx
    mov si,1
    mov bl,C_YELLOW
    call gfxFillRect
    jmp dag_next
dag_vertical:
    add ax,7
    add dx,1
    mov cx,3
    mov si,14
    mov bl,C_ORANGE
    call gfxFillRect
    inc ax
    mov cx,1
    mov bl,C_YELLOW
    call gfxFillRect
dag_next:
    inc di
    jmp dag_loop
dag_done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
drawAllGates ENDP

; DI = attacking defense, actual target recorded by attackEnemies.
; Solid AV laser, dashed IPS tracers, IDS purple and Honeypot orange.
; Firewall is represented by its gate and impact flash, not a beam.
drawAttackRay PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    cmp defType[di],1
    je dar_done
    xor bx,bx
    mov bl,shotEnemy[di]
    cmp bx,ENEMY_MAX
    jae dar_cell
    mov si,bx
    shl bx,1
    cmp enemyHP[bx],0
    je dar_cell
    xor bx,bx
    mov bl,enemyPos[si]
    cmp bx,PATH_TOTAL
    jae dar_cell
    mov al,pathCells[bx]
    cmp al,defTarget[di]
    jne dar_cell
    call enemyVisualPixel
    jmp dar_pixel
dar_cell:
    mov al,defTarget[di]
    call cellToPixel
dar_pixel:
    add ax,8
    add dx,8
    mov cx,ax
    mov si,dx
    mov al,defCell[di]
    call cellToPixel
    add ax,8
    add dx,8
    mov lineStyle,0
    mov bl,C_GREEN
    cmp defType[di],2
    je dar_draw
    mov lineStyle,1
    mov bl,C_CYAN
    cmp defType[di],3
    je dar_draw
    mov bl,C_PURPLE
    cmp defType[di],4
    je dar_draw
    mov bl,C_ORANGE
dar_draw:
    call gfxLine
    cmp defType[di],2
    jne dar_ips
    cmp defFlash[di],1
    jbe dar_done
    inc dx
    inc si
    mov bl,C_WHITE
    call gfxLine
    jmp dar_done
dar_ips:
    cmp defType[di],3
    jne dar_done
    call drawIPSAnimation
dar_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
drawAttackRay ENDP

; Integer Bresenham: AX/DX start, CX/SI end, BL palette color.
; Only valid in-bounds endpoints accepted. The line is monotonic between
; endpoints; all offsets remain below 64000. Increment offset instead of
; multiplying for every pixel. lineStyle=1 draws three of each eight pixels.
gfxLine PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push es
    cmp ax,SCREEN_W
    jae gl_done
    cmp dx,SCREEN_H
    jae gl_done
    cmp cx,SCREEN_W
    jae gl_done
    cmp si,SCREEN_H
    jae gl_done
    mov lineX,ax
    mov lineY,dx
    mov lineEndX,cx
    mov lineEndY,si
    sub cx,ax
    mov lineStepX,1
    jns gl_pos_x
    neg cx
    mov lineStepX,-1
gl_pos_x:
    mov lineDX,cx
    sub si,dx
    mov lineStepY,1
    mov lineStepOffsetY,320
    jns gl_pos_y
    neg si
    mov lineStepY,-1
    mov lineStepOffsetY,-320
gl_pos_y:
    neg si
    mov lineDY,si
    add cx,si
    mov lineErr,cx
    mov ax,lineY
    mov cx,320
    mul cx
    add ax,lineX
    mov di,ax
    mov ax,SEG frameBuffer
    mov es,ax
    mov lineCount,0
    cmp testFlag,1
    je gl_loop
    mov al,visualPhase
    shl al,1
    mov lineCount,al
gl_loop:
    cmp lineStyle,0
    je gl_pixel
    mov al,lineCount
    and al,7
    cmp al,3
    jae gl_skip
gl_pixel:
    mov es:[di],bl
gl_skip:
    inc lineCount
    mov ax,lineX
    cmp ax,lineEndX
    jne gl_step
    mov ax,lineY
    cmp ax,lineEndY
    je gl_done
gl_step:
    mov ax,lineErr
    shl ax,1
    cmp ax,lineDY
    jl gl_y
    mov cx,lineDY
    add lineErr,cx
    mov cx,lineStepX
    add lineX,cx
    add di,cx
gl_y:
    cmp ax,lineDX
    jg gl_loop
    mov cx,lineDX
    add lineErr,cx
    mov cx,lineStepY
    add lineY,cx
    add di,lineStepOffsetY
    jmp gl_loop
gl_done:
    pop es
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
gfxLine ENDP
