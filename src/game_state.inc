; Reset restores the full gameplay state and marks route cells.
resetGame PROC NEAR
    call speakerStop
    push ax
    push bx
    push cx
    push si
    push di
    push es
    mov ax,ds
    mov es,ax
    mov di,OFFSET resetBegin
    mov cx,OFFSET resetEnd - OFFSET resetBegin
    xor al,al
    cld
    rep stosb
    mov visualPhase,4
    mov serverHP,START_HP
    mov credits,START_CREDITS
    cmp difficulty,1
    jne rg_hard
    mov credits,450
    jmp rg_diff_done
rg_hard:
    cmp difficulty,2
    jne rg_diff_done
    mov credits,225
rg_diff_done:
    mov wave,1
    mov cursorX,1
    mov cursorY,0
    mov selected,1
    xor si,si
rg_path:
    xor bx,bx
    mov bl,pathCells[si]
    mov board[bx],0FFh
    inc si
    cmp si,PATH_TOTAL
    jb rg_path
    call startWave
    mov state,STATE_PLAY
    call resetMatchClock
    call resetTimer
    pop es
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    ret
resetGame ENDP

startWave PROC NEAR
    mov sellPending,0
    push ax
    mov al,wave
    shl al,1
    add al,4
    mov remaining,al
    mov spawned,0
    mov spawnDelay,0
    mov preparing,1
    mov statusCode,0
    mov backdropReady,0
    mov ax,serverHP
    mov waveStartHP,ax
    call startBanner
    call maxDefense
    cmp selected,al
    jbe sw_selection
    mov selected,1
sw_selection:
    push cx
    push si
    xor si,si
    mov cx,DEF_MAX
sw_clear:
    mov defFlash[si],0
    inc si
    loop sw_clear
    pop si
    pop cx
    pop ax
    ret
startWave ENDP

; Explicitly begin a wave, never spend player planning time.
launchWave PROC NEAR
    cmp preparing,1
    jne lw_done
    mov preparing,0
    mov bannerTicks,0
    mov statusCode,0
    call resetTimer
lw_done:
    ret
launchWave ENDP

resetTimer PROC NEAR
    push ax
    push cx
    push dx
    xor ah,ah
    int 1Ah
    mov lastTickLow,dx
    mov visualClock,dx
    mov lastTickHigh,cx
    pop dx
    pop cx
    pop ax
    ret
resetTimer ENDP

; CF=1 on due tick; midnight or long gaps rebase, no catch-up burst.
tickDue PROC NEAR
    push ax
    push bx
    push cx
    push dx
    xor ah,ah
    int 1Ah
    mov ax,dx
    mov bx,cx
    sub ax,lastTickLow
    sbb bx,lastTickHigh
    or bx,bx
    jnz td_rebase
    cmp ax,200
    ja td_rebase
    cmp ax,TICK_INTERVAL
    jb td_no
    mov lastTickLow,dx
    mov visualClock,dx
    mov lastTickHigh,cx
    stc
    jmp td_done
td_rebase:
    mov lastTickLow,dx
    mov lastTickHigh,cx
td_no:
    clc
td_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
tickDue ENDP

; Main simulation step is explicitly frozen in all non-playing states.
updateGame PROC NEAR
    cmp state,STATE_PLAY
    jne ug_done
    cmp preparing,1
    je ug_done
    xor animationFrame,1
    call ageEffects
    cmp serverHP,0
    je ug_loss
    cmp spawnDelay,0
    je ug_spawn
    dec spawnDelay
ug_spawn:
    cmp spawnDelay,0
    jne ug_move
    cmp remaining,0
    je ug_move
    call spawnEnemy
ug_move:
    call moveEnemies
    cmp serverHP,0
    je ug_loss
    call attackEnemies
    cmp remaining,0
    jne ug_done
    call anyEnemy
    or al,al
    jnz ug_done
    inc wavesCleared
    mov ax,100
    call addCredits
    mov ax,200
    call addScore
    mov ax,serverHP
    cmp ax,waveStartHP
    jne ug_wave_done
    mov ax,50
    call addCredits
    mov ax,100
    call addScore
ug_wave_done:
    cmp wave,WAVE_MAX
    jae ug_win
    inc wave
    call startWave
    jmp ug_done
ug_loss:
    mov state,STATE_LOSE
    call finishMatch
    mov ax,4000
    call soundCue
    jmp ug_done
ug_win:
    mov state,STATE_WIN
    mov ax,2500
    call addScore
    call finishMatch
    mov ax,850
    call soundCue
ug_done:
    ret
updateGame ENDP
