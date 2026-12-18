; Phase 13–14: isolated score persistence, speaker gate, animated state,
; additional placement limits and restart regression.
testPolish PROC NEAR
    mov BYTE PTR testStep,'1'
    mov BYTE PTR testStep+1,'0'
    mov scorePath,OFFSET testScoreFile
    mov dx,scorePath
    mov ah,41h
    int 21h
    call loadBest
    cmp bestCore,0
    jne tp_fail
    cmp bestEnhanced,0
    jne tp_fail
    mov enhancedMode,0
    mov score,1234
    call updateBest
    mov enhancedMode,1
    mov score,2500
    call updateBest
    mov score,10
    call updateBest
    call loadBest
    cmp bestCore,1234
    jne tp_fail
    cmp bestEnhanced,2500
    jne tp_fail
    call resetGame
    cmp bestEnhanced,2500
    jne tp_fail
    cmp score,0
    jne tp_fail
    ; Truncated file must be treated as invalid, not as a partial record.
    mov dx,scorePath
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc tp_fail
    mov bx,ax
    mov ah,3Eh
    int 21h
    jc tp_fail
    call loadBest
    cmp bestCore,0
    jne tp_fail
    cmp bestEnhanced,0
    jne tp_fail
    mov dx,scorePath
    mov ah,41h
    int 21h
    jc tp_fail

    ; Speaker starts and is disabled by M, pause, and timed service.
    mov BYTE PTR testStep+1,'1'
    call launchWave
    mov soundEnabled,1
    mov ax,1500
    call speakerStart
    cmp soundActive,1
    jne tp_fail
    in al,61h
    and al,3
    cmp al,3
    jne tp_fail
    mov ax,'M'
    call handleKey
    cmp soundEnabled,0
    jne tp_fail
    in al,61h
    test al,3
    jnz tp_fail
    mov ax,1500
    call speakerStart
    cmp soundActive,0
    jne tp_fail
    mov ax,'M'
    call handleKey
    mov ax,1500
    call speakerStart
    sub soundTick,3
    call soundService
    cmp soundActive,0
    jne tp_fail
    in al,61h
    test al,3
    jnz tp_fail
    mov ax,1500
    call speakerStart
    mov ax,'P'
    call handleKey
    cmp state,STATE_PAUSE
    jne tp_fail
    in al,61h
    test al,3
    jnz tp_fail
    mov al,animationFrame
    push ax
    call updateGame
    pop ax
    cmp animationFrame,al
    jne tp_fail
    mov ax,'P'
    call handleKey
    call updateGame
    cmp animationFrame,1
    jne tp_fail
    call drawState
    mov dx,OFFSET framePulse
    call saveFrame
    jc tp_fail
    ; Defense pool must reject a placement even when sufficient credits.
    mov BYTE PTR testStep+1,'2'
    call resetGame
    xor si,si
tp_fill:
    mov defType[si],1
    inc si
    cmp si,DEF_MAX
    jb tp_fill
    mov selected,1
    mov cursorX,0
    mov cursorY,0
    call deployDefense
    jnc tp_fail
    cmp credits,START_CREDITS
    jne tp_fail
    cmp board[0],0
    jne tp_fail
    call resetGame
    cmp defType[DEF_MAX-1],0
    jne tp_fail
    cmp animationFrame,0
    jne tp_fail
    mov score,0FFFEh
    mov ax,10
    call addScore
    cmp score,0FFFFh
    jne tp_fail
    call speakerStop
    clc
    ret
tp_fail:
    call speakerStop
    stc
    ret
testPolish ENDP
