; Test scaled enemy health, real movement interpolation and actual reward.
testVisual PROC NEAR
    mov BYTE PTR testStep,'4'
    mov BYTE PTR testStep+1,'0'
    mov enhancedMode,1
    call resetGame
    mov enemyType[0],5
    mov enemyHP[0],55
    xor di,di
    call enemyBarWidth
    cmp cx,12
    jne tv_fail
    mov enemyHP[0],27
    call enemyBarWidth
    cmp cx,5
    jne tv_fail
    mov enemyHP[0],1
    call enemyBarWidth
    cmp cx,1
    jne tv_fail
    mov enemyHP[0],27
    mov enemyPos[0],2
    mov lastEnemyPos[0],1
    mov visualPhase,2
    xor si,si
    call enemyVisualPixel
    cmp ax,24
    jne tv_fail
    cmp dx,32
    jne tv_fail
    mov visualPhase,4
    call enemyVisualPixel
    cmp ax,32
    jne tv_fail
    mov enemyReveal[0],1
    mov cursorX,4
    mov cursorY,2
    mov wave,2
    mov selected,3
    call deployDefense
    jc tv_fail
    call drawState
    mov dx,OFFSET frameVisual
    call saveFrame
    jc tv_fail
    call resetGame
    mov selected,2
    mov cursorX,2
    call deployDefense
    jc tv_fail
    mov enemyHP[0],6
    mov enemyType[0],1
    mov enemyPos[0],2
    mov enemyReveal[0],1
    call attackEnemies
    cmp rewardLife[0],2
    jne tv_fail
    cmp rewardCell[0],22
    jne tv_fail
    cmp credits,250
    jne tv_fail
    call drawState
    mov dx,OFFSET frameReward
    call saveFrame
    jc tv_fail
    call ageEffects
    cmp rewardLife[0],1
    jne tv_fail
    call ageEffects
    cmp rewardLife[0],0
    jne tv_fail
    call resetGame
    cmp rewardLife[0],0
    jne tv_fail
    mov state,STATE_MENU
    mov ax,'D'
    call handleKey
    cmp difficulty,1
    jne tv_fail
    call resetGame
    cmp credits,450
    jne tv_fail
    mov state,STATE_MENU
    mov ax,'D'
    call handleKey
    cmp difficulty,2
    jne tv_fail
    call resetGame
    cmp credits,225
    jne tv_fail
    mov state,STATE_MENU
    mov ax,'D'
    call handleKey
    cmp difficulty,0
    jne tv_fail
    call resetGame
    cmp credits,300
    jne tv_fail
    mov visualPhase,1
    mov bl,C_BG
    call gfxClear
    mov ax,10
    mov dx,10
    mov cx,30
    mov si,30
    call drawIPSAnimation
    push es
    mov ax,SEG frameBuffer
    mov es,ax
    cmp BYTE PTR es:[320*14+14],C_WHITE
    jne tv_pixel_fail
    cmp BYTE PTR es:[320*20+20],C_WHITE
    jne tv_pixel_fail
    pop es
    clc
    ret
tv_pixel_fail:
    pop es
tv_fail:
    stc
    ret
testVisual ENDP
