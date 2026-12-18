; Deterministic integration tests use the same state, input, placement,
; movement and update procedures as normal play. CF=1 failure.
testCore PROC NEAR
    mov enhancedMode,0
    mov BYTE PTR testStep+1,'1'
    mov state,STATE_MENU
    mov menuChoice,0
    call drawState
    mov dx,OFFSET frameTitle
    call saveFrame
    jc tc_fail
    mov ax,5000h
    call handleKey
    cmp menuChoice,1
    jne tc_fail
    mov ax,000Dh
    call handleKey
    cmp state,STATE_HELP
    jne tc_fail
    call drawState
    mov dx,OFFSET frameHelp
    call saveFrame
    jc tc_fail
    mov ax,001Bh
    call handleKey
    cmp state,STATE_MENU
    jne tc_fail
    mov ax,000Dh
    call handleKey
    cmp state,STATE_PLAY
    jne tc_fail

    mov BYTE PTR testStep+1,'2'
    cmp credits,START_CREDITS
    jne tc_fail
    cmp serverHP,START_HP
    jne tc_fail
    cmp wave,1
    jne tc_fail
    cmp board[20],0FFh
    jne tc_fail
    mov cursorX,0
    mov cursorY,0
    mov ax,4B00h
    call handleKey
    mov ax,4800h
    call handleKey
    cmp cursorX,0
    jne tc_fail
    cmp cursorY,0
    jne tc_fail
    mov cursorX,19
    mov cursorY,9
    mov ax,4D00h
    call handleKey
    mov ax,5000h
    call handleKey
    cmp cursorX,19
    jne tc_fail
    cmp cursorY,9
    jne tc_fail
    ; Valid placement through the key dispatcher.
    mov cursorX,5
    mov cursorY,2
    mov ax,'3'
    call handleKey
    mov ax,000Dh
    call handleKey
    cmp credits,150
    jne tc_fail
    cmp board[45],3
    jne tc_fail
    call deployDefense
    jnc tc_fail
    cmp credits,150
    jne tc_fail
    mov cursorX,0
    mov cursorY,1
    call deployDefense
    jnc tc_fail
    mov cursorX,0
    mov cursorY,0
    mov credits,1
    call deployDefense
    jnc tc_fail
    cmp credits,1
    jne tc_fail
    mov credits,150
    mov cursorX,9
    mov cursorY,4
    mov ax,32
    call handleKey
    call updateGame
    cmp remaining,5
    jne tc_fail
    call drawState
    mov dx,OFFSET frameGame
    call saveFrame
    jc tc_fail
    mov BYTE PTR testStep+1,'3'
    mov al,remaining
    push ax
    mov ax,'P'
    call handleKey
    call updateGame
    pop ax
    cmp remaining,al
    jne tc_fail
    cmp state,STATE_PAUSE
    jne tc_fail
    call drawState
    mov dx,OFFSET framePause
    call saveFrame
    jc tc_fail
    mov ax,'P'
    call handleKey
    cmp state,STATE_PLAY
    jne tc_fail
    mov ax,'P'
    call handleKey
    mov ax,001Bh
    call handleKey
    cmp state,STATE_MENU
    jne tc_fail

    ; Loss and health clamp on actual last-cell collision.
    mov BYTE PTR testStep+1,'4'
    call resetGame
    call launchWave
    mov serverHP,5
    mov remaining,0
    mov enemyHP[0],5
    mov enemyType[0],3
    mov enemyPos[0],PATH_LEN-2
    mov enemyWait[0],1
    call updateGame
    cmp serverHP,0
    jne tc_fail
    cmp enemyHP[0],0
    jne tc_fail
    cmp state,STATE_LOSE
    jne tc_fail
    call updateGame
    cmp serverHP,0
    jne tc_fail
    call drawState
    mov dx,OFFSET frameLose
    call saveFrame
    jc tc_fail
    mov ax,000Dh
    call handleKey
    cmp state,STATE_PLAY
    jne tc_fail
    cmp serverHP,100
    jne tc_fail
    cmp credits,300
    jne tc_fail
    cmp score,0
    jne tc_fail
    call anyEnemy
    or al,al
    jnz tc_fail
    cmp defType[0],0
    jne tc_fail
    cmp board[45],0
    jne tc_fail

    ; Pool bounds and distance arithmetic.
    mov BYTE PTR testStep+1,'5'
    xor bx,bx
tc_full:
    mov enemyHP[bx],1
    add bx,2
    cmp bx,ENEMY_MAX*2
    jb tc_full
    mov remaining,2
    call spawnEnemy
    cmp remaining,2
    jne tc_fail
    call resetGame
    mov ax,1500h
    call cellDist2
    cmp ax,2
    jne tc_fail
    ; One-time damage and rewards through real targeting.
    mov cursorX,1
    mov cursorY,0
    mov selected,1
    call deployDefense
    jc tc_fail
    mov enemyHP[0],2
    mov enemyType[0],1
    mov enemyReveal[0],1
    mov enemyPos[0],1
    call attackEnemies
    cmp enemyHP[0],0
    jne tc_fail
    cmp credits,280
    jne tc_fail
    cmp score,50
    jne tc_fail
    call attackEnemies
    cmp score,50
    jne tc_fail
    mov credits,0FFFEh
    mov ax,10
    call addCredits
    cmp credits,0FFFFh
    jne tc_fail

    ; Full five-wave deterministic victory from fresh state and legal
    ; purchases only, without changing HP, score, waves or enemy records.
    mov BYTE PTR testStep+1,'6'
    call resetGame
    mov ax,'3'
    call handleKey
    mov cursorX,5
    mov cursorY,2
    mov ax,000Dh
    call handleKey
    mov cursorX,10
    mov cursorY,7
    mov ax,000Dh
    call handleKey
    cmp credits,0
    jne tc_fail
    mov bp,1200
tc_play:
    call launchWave
    call updateGame
    cmp state,STATE_WIN
    je tc_won
    cmp state,STATE_LOSE
    je tc_fail
    dec bp
    jnz tc_play
    jmp tc_fail
tc_won:
    cmp wave,WAVE_MAX
    jne tc_fail
    cmp serverHP,0
    je tc_fail
    cmp score,2500
    jne tc_fail
    cmp remaining,0
    jne tc_fail
    call anyEnemy
    or al,al
    jnz tc_fail
    call drawState
    mov dx,OFFSET frameWin
    call saveFrame
    jc tc_fail
    mov ax,'X'
    call handleKey
    cmp state,STATE_EXIT
    jne tc_fail
    clc
    ret
tc_fail:
    stc
    ret
testCore ENDP
