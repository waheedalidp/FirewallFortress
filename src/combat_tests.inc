testCombat PROC NEAR
    mov BYTE PTR testStep,'3'
    mov BYTE PTR testStep+1,'0'
    mov enhancedMode,0
    call resetGame
    mov cursorX,19
    mov cursorY,0
    call deployDefense
    jnc tcom_fail
    cmp statusCode,9
    jne tcom_fail
    cmp credits,300
    jne tcom_fail
    mov cursorX,1
    call deployDefense
    jc tcom_fail
    cmp defGate[0],2
    jne tcom_fail
    call drawState
    mov dx,OFFSET frameGate
    call saveFrame
    jc tcom_fail
    mov enemyHP[0],6
    mov enemyType[0],1
    mov enemyReveal[0],1
    mov enemyPos[0],0
    mov enemyWait[0],1
    call moveEnemies
    cmp enemyPos[0],1
    jne tcom_fail
    cmp enemyWait[0],3
    jne tcom_fail
    mov enhancedMode,1
    mov wave,4
    call upgradeDefense
    jc tcom_fail
    mov enemyPos[0],0
    mov enemyWait[0],1
    call moveEnemies
    cmp enemyWait[0],4
    jne tcom_fail
    call resetGame
    cmp defGate[0],0
    jne tcom_fail

    mov BYTE PTR testStep+1,'1'
    mov enhancedMode,0
    mov selected,2
    mov cursorX,2
    call deployDefense
    jc tcom_fail
    call launchWave
    mov enemyHP[0],12
    mov enemyType[0],1
    mov enemyReveal[0],1
    mov enemyPos[0],2
    call attackEnemies
    cmp enemyHP[0],3
    jne tcom_fail
    cmp defTarget[0],22
    jne tcom_fail
    call drawState
    mov dx,OFFSET frameLaser
    call saveFrame
    jc tcom_fail
    call resetGame
    mov wave,2
    mov selected,3
    mov cursorX,3
    call deployDefense
    jc tcom_fail
    call launchWave
    mov enemyHP[0],6
    mov enemyType[0],1
    mov enemyReveal[0],1
    mov enemyPos[0],3
    call attackEnemies
    cmp enemyHP[0],4
    jne tcom_fail
    cmp defTarget[0],23
    jne tcom_fail
    call drawState
    mov dx,OFFSET frameTracer
    call saveFrame
    jc tcom_fail

    ; Direct signed diagonal and horizontal line pixels with clipped input.
    mov BYTE PTR testStep+1,'2'
    mov bl,C_BG
    call gfxClear
    mov lineStyle,0
    mov ax,10
    mov dx,10
    mov cx,4
    mov si,4
    mov bl,C_WHITE
    call gfxLine
    mov ax,4
    mov dx,4
    mov cx,10
    mov si,4
    mov bl,C_YELLOW
    call gfxLine
    push es
    mov ax,SEG frameBuffer
    mov es,ax
    cmp BYTE PTR es:[320*10+10],C_WHITE
    jne tcom_line_fail
    cmp BYTE PTR es:[320*7+7],C_WHITE
    jne tcom_line_fail
    cmp BYTE PTR es:[320*4+4],C_YELLOW
    jne tcom_line_fail
    cmp BYTE PTR es:[320*4+10],C_YELLOW
    jne tcom_line_fail
    cmp BYTE PTR es:[320*5+10],C_BG
    jne tcom_line_fail
    pop es
    clc
    ret
tcom_line_fail:
    pop es
tcom_fail:
    stc
    ret
testCombat ENDP
