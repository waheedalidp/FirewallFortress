; v1.1 usability tests: real frame gate, build phase, cursor preview,
; launch and next-wave planning, actual shot marker and state reset.
testUX PROC NEAR
    mov BYTE PTR testStep,'2'
    mov BYTE PTR testStep+1,'0'
    mov enhancedMode,0
    call resetGame
    cmp preparing,1
    jne tu_fail
    mov bp,20
tu_wait:
    call updateGame
    dec bp
    jnz tu_wait
    cmp remaining,6
    jne tu_fail
    cmp serverHP,100
    jne tu_fail
    cmp spawned,0
    jne tu_fail
    call checkPlacement
    jc tu_fail
    call drawState
    mov dx,OFFSET framePrep
    call saveFrame
    jc tu_fail
    mov cursorX,0
    mov cursorY,1
    call checkPlacement
    jnc tu_fail
    cmp al,1
    jne tu_fail
    mov ax,13
    call handleKey
    cmp statusCode,1
    jne tu_fail
    cmp credits,300
    jne tu_fail
    call drawState
    mov dx,OFFSET frameBlocked
    call saveFrame
    jc tu_fail
    mov cursorX,1
    mov cursorY,0
    mov ax,13
    call handleKey
    cmp statusCode,6
    jne tu_fail
    cmp credits,250
    jne tu_fail
    call checkPlacement
    jnc tu_fail
    cmp al,2
    jne tu_fail
    mov ax,'P'
    call handleKey
    mov ax,32
    call handleKey
    cmp preparing,1
    jne tu_fail
    mov ax,'P'
    call handleKey
    mov ax,32
    call handleKey
    cmp preparing,0
    jne tu_fail
    call updateGame
    cmp spawned,1
    jne tu_fail
    cmp defFlash[0],1
    jne tu_fail
    cmp defTarget[0],21
    jne tu_fail
    call drawState
    mov dx,OFFSET frameShot
    call saveFrame
    jc tu_fail
    ; Wave transition re-enters build mode; no simulation until Space.
    mov remaining,0
    mov enemyHP[0],0
    call updateGame
    cmp wave,2
    jne tu_fail
    cmp preparing,1
    jne tu_fail
    cmp remaining,8
    jne tu_fail
    call updateGame
    cmp spawned,0
    jne tu_fail
    call resetGame
    cmp wave,1
    jne tu_fail
    cmp defFlash[0],0
    jne tu_fail
    cmp preparing,1
    jne tu_fail
    clc
    ret
tu_fail:
    stc
    ret
testUX ENDP
