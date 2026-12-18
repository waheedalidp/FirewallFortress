; Full playable path: only legal purchases, real spawn and combat. Use the
; same strategy on every wave, buy from available credits, never mutate HP.
campaignPlay PROC NEAR
    mov bp,3500
cplay_build:
    cmp enhancedMode,1
    jne cplay_general
    cmp wave,3
    jb cplay_general
    mov si,OFFSET testIDSList
    call testBuyList
cplay_general:
    mov si,OFFSET testBuildList
    call testBuyList
    call launchWave
cplay_step:
    call updateGame
    cmp state,STATE_WIN
    je cplay_win
    cmp state,STATE_LOSE
    je cplay_fail
    dec bp
    jz cplay_fail
    cmp preparing,1
    je cplay_build
    jmp cplay_step
cplay_win:
    clc
    ret
cplay_fail:
    mov BYTE PTR testStep,'P'
    mov al,wave
    add al,'0'
    mov testStep+1,al
    stc
    ret
campaignPlay ENDP

testBuyList PROC NEAR
    mov al,[si]
    or al,al
    jz tbl_done
    mov selected,al
    mov al,[si+1]
    xor ah,ah
    mov bl,20
    div bl
    mov cursorY,al
    mov cursorX,ah
    call deployDefense
    add si,2
    jmp testBuyList
tbl_done:
    ret
testBuyList ENDP

testCampaign PROC NEAR
    mov BYTE PTR testStep,'5'
    mov BYTE PTR testStep+1,'0'
    mov enhancedMode,1
    mov difficulty,0
    call resetGame
    cmp board[80],0FFh
    jne tca_fail
    cmp board[193],0FFh
    jne tca_fail
    mov selected,3
    mov cursorX,5
    mov cursorY,2
    call deployDefense
    jnc tca_fail
    cmp statusCode,10
    jne tca_fail
    mov selected,2
    call deployDefense
    jc tca_fail
    cmp deployedCount,1
    jne tca_fail
    mov wave,2
    call startWave
    cmp defType[0],2
    jne tca_fail
    mov spawned,1
    call spawnEnemy
    cmp enemyPos[0],40
    jne tca_fail
    mov enemyPos[0],45
    mov enemyWait[0],1
    call moveEnemies
    cmp enemyPos[0],9
    jne tca_fail
    mov wave,4
    call startWave
    mov spawned,2
    call spawnEnemy
    cmp enemyPos[1],46
    jne tca_fail
    mov enemyPos[1],59
    mov enemyWait[1],1
    call moveEnemies
    cmp enemyPos[1],28
    jne tca_fail
    call drawState
    mov dx,OFFSET frameRoutes
    call saveFrame
    jc tca_fail
    call drawGame
    call drawWaveBanner
    call gfxPresent
    mov dx,OFFSET frameBanner
    call saveFrame
    jc tca_fail
    mov inspectFlag,1
    call drawState
    mov dx,OFFSET frameInspect
    call saveFrame
    jc tca_fail

    mov BYTE PTR testStep+1,'1'
    call resetMatchClock
    sub clockLow,182
    sbb clockHigh,0
    call matchClockService
    cmp elapsedSeconds,10
    jb tca_fail
    cmp elapsedSeconds,11
    ja tca_fail
    cmp combatSeconds,0
    jne tca_fail
    mov state,STATE_PAUSE
    mov ax,elapsedSeconds
    push ax
    sub clockLow,182
    sbb clockHigh,0
    call matchClockService
    pop ax
    cmp elapsedSeconds,ax
    jne tca_fail

    mov BYTE PTR testStep+1,'2'
    call clearLeaderboard
    mov enhancedMode,0
    mov difficulty,0
    call resetGame
    mov selected,2
    call deployDefense
    jc tca_fail
    mov ax,'R'
    call handleKey
    cmp sellPrice,100
    jne tca_fail
    mov ax,'N'
    call handleKey
    cmp defType[0],2
    jne tca_fail
    mov ax,'R'
    call handleKey
    mov ax,'Y'
    call handleKey
    cmp credits,START_CREDITS
    jne tca_fail
    cmp board[1],0
    jne tca_fail
    call deployDefense
    jc tca_fail
    mov preparing,0
    mov ax,'R'
    call handleKey
    mov ax,'Y'
    call handleKey
    cmp credits,START_CREDITS-30
    jne tca_fail
    mov enhancedMode,1
    call resetGame
    mov wave,4
    call startWave
    mov selected,2
    call deployDefense
    jc tca_fail
    call upgradeDefense
    jc tca_fail
    mov preparing,0
    mov ax,'R'
    call handleKey
    cmp sellPrice,122
    jne tca_fail
    mov ax,'Y'
    call handleKey
    cmp credits,247
    jne tca_fail
    mov enhancedMode,0
    call resetGame
    mov state,STATE_WIN
    mov score,11700
    mov elapsedSeconds,240
    mov serverHP,100
    mov playerName[0],'A'
    mov nameLength,1
    mov al,32
    call handleName
    mov bp,14
tca_long:
    mov al,'X'
    call handleName
    dec bp
    jnz tca_long
    mov al,'Z'
    call handleName
    cmp nameLength,16
    jne tca_fail
    cmp playerName[16],0
    jne tca_fail
    call finishMatch
    cmp rating,100
    jne tca_fail
    cmp rankLetter,'S'
    jne tca_fail
    cmp leaderPosition,1
    jne tca_fail
    mov score,10238
    mov elapsedSeconds,300
    mov serverHP,80
    mov playerName[1],0
    mov nameLength,1
    mov playerName[0],'B'
    call finishMatch
    cmp rating,83
    jne tca_fail
    cmp rankLetter,'A'
    jne tca_fail
    cmp leaderPosition,2
    jne tca_fail
    cmp leaderRows[0],'A'
    jne tca_fail
    cmp leaderRows[24],'B'
    jne tca_fail
    mov enhancedMode,1
    mov difficulty,2
    mov score,13250
    mov playerName[0],'C'
    call finishMatch
    cmp leaderPosition,1
    jne tca_fail
    cmp leaderRows[600],'C'
    jne tca_fail
    mov leaderPath,OFFSET leaderTest
    call saveLeaderboard
    jc tca_fail
    call clearLeaderboard
    call loadLeaderboard
    cmp leaderRows[1],32
    jne tca_fail
    cmp leaderRows[15],'X'
    jne tca_fail
    cmp leaderRows[16],0
    jne tca_fail
    cmp leaderRows[0],'A'
    jne tca_fail
    cmp leaderRows[24],'B'
    jne tca_fail
    cmp leaderRows[600],'C'
    jne tca_fail
    mov dx,leaderPath
    mov ah,41h
    int 21h
    jc tca_fail
    mov leaderPath,OFFSET leaderFile
    mov enhancedMode,0
    mov difficulty,0
    mov state,STATE_SCORES
    call drawState
    mov dx,OFFSET frameRanks
    call saveFrame
    jc tca_fail
    mov state,STATE_CONFIG
    call drawState
    mov dx,OFFSET frameConfig
    call saveFrame
    jc tca_fail
    mov state,STATE_ENC
    mov encyPage,4
    call drawState
    mov dx,OFFSET frameEncy
    call saveFrame
    jc tca_fail
    clc
    ret
tca_fail:
    stc
    ret
testCampaign ENDP
