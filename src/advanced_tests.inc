; Phase 12 tests: enhanced mode, detection, upgrades, decoy slow,
; boss creation, full enhanced-mode victory. Uses actual engine.
testPlace PROC NEAR
    mov selected,al
    mov cursorX,bl
    mov cursorY,bh
    call deployDefense
    ret
testPlace ENDP

testAdvanced PROC NEAR
    mov BYTE PTR testStep+1,'7'
    mov state,STATE_MENU
    mov enhancedMode,0
    mov ax,'E'
    call handleKey
    cmp enhancedMode,1
    jne ta_fail
    call resetGame
    ; Spyware spawns hidden in wave three and normal defenses cannot hit it.
    mov wave,3
    mov spawned,3
    mov remaining,1
    call spawnEnemy
    cmp enemyType[0],4
    jne ta_fail
    cmp enemyReveal[0],0
    jne ta_fail
    mov ax,1
    mov bx,0001h
    call testPlace
    jc ta_fail
    call attackEnemies
    cmp enemyHP[0],8
    jne ta_fail
    mov ax,4
    mov bx,0002h
    call testPlace
    jc ta_fail
    call attackEnemies
    cmp enemyReveal[0],1
    jne ta_fail
    cmp enemyHP[0],8
    jae ta_fail
    mov ax,'U'
    call handleKey
    cmp defLevel[1],2
    jne ta_fail
    cmp credits,100
    jne ta_fail
    call upgradeDefense
    jnc ta_fail
    cmp credits,100
    jne ta_fail

    ; Upgraded firewall reaches squared distance ten and does four damage.
    call resetGame
    mov ax,1
    mov bx,0001h
    call testPlace
    jc ta_fail
    call upgradeDefense
    jc ta_fail
    mov enemyHP[0],5
    mov enemyType[0],1
    mov enemyReveal[0],1
    mov enemyPos[0],4
    call attackEnemies
    cmp enemyHP[0],1
    jne ta_fail

    mov BYTE PTR testStep+1,'8'
    call resetGame
    mov ax,5
    mov bx,0001h
    call testPlace
    jc ta_fail
    mov enemyHP[0],6
    mov enemyType[0],1
    mov enemyReveal[0],1
    mov enemyPos[0],1
    mov enemyWait[0],1
    call attackEnemies
    cmp enemyHP[0],6
    jne ta_fail
    cmp enemySlow[0],1
    jne ta_fail
    call moveEnemies
    cmp enemyPos[0],2
    jne ta_fail
    cmp enemyWait[0],4
    jne ta_fail
    cmp enemySlow[0],0
    jne ta_fail
    ; Capture enhanced board with IDS, Honeypot and an upgraded unit.
    call resetGame
    mov ax,4
    mov bx,0203h
    call testPlace
    jc ta_fail
    mov ax,5
    mov bx,0709h
    call testPlace
    jc ta_fail
    mov cursorX,3
    mov cursorY,2
    call upgradeDefense
    jc ta_fail
    call drawState
    mov dx,OFFSET frameAdvanced
    call saveFrame
    jc ta_fail
    ; Last scheduled enemy in enhanced wave five is the boss.
    call resetGame
    mov wave,5
    mov remaining,1
    call spawnEnemy
    cmp enemyType[0],5
    jne ta_fail
    cmp enemyHP[0],55
    jne ta_fail
    call drawState
    mov dx,OFFSET frameBoss
    call saveFrame
    jc ta_fail

    ; Full enhanced playthrough using initial credits + earned rewards.
    mov BYTE PTR testStep+1,'9'
    call resetGame
    mov ax,3
    mov bx,0205h
    call testPlace
    jc ta_fail
    mov ax,1
    mov bx,0001h
    call testPlace
    jc ta_fail
    mov ax,4
    mov bx,0203h
    call testPlace
    jc ta_fail
    mov bp,1600
    mov testBuildWave,1
ta_play:
    call launchWave
    call updateGame
    cmp state,STATE_WIN
    je ta_won
    cmp state,STATE_LOSE
    je ta_fail
    mov al,wave
    cmp al,testBuildWave
    je ta_next_tick
    mov testBuildWave,al
    cmp al,2
    jne ta_wave3
    mov ax,3
    mov bx,070Ah
    call testPlace
    jc ta_fail
    jmp ta_next_tick
ta_wave3:
    cmp al,3
    jne ta_wave4
    mov ax,2
    mov bx,050Ah
    call testPlace
    jc ta_fail
    mov ax,5
    mov bx,0709h
    call testPlace
    jc ta_fail
    jmp ta_next_tick
ta_wave4:
    cmp al,4
    jne ta_wave5
    mov ax,3
    mov bx,040Ch
    call testPlace
    jc ta_fail
    jmp ta_next_tick
ta_wave5:
    mov ax,2
    mov bx,070Bh
    call testPlace
    jc ta_fail
    mov ax,4
    mov bx,060Ah
    call testPlace
    jc ta_fail
ta_next_tick:
    dec bp
    jnz ta_play
    jmp ta_fail
ta_won:
    cmp wave,5
    jne ta_fail
    cmp serverHP,0
    je ta_fail
    cmp score,2500
    jne ta_fail
    cmp remaining,0
    jne ta_fail
    call anyEnemy
    or al,al
    jnz ta_fail
    clc
    ret
ta_fail:
    stc
    ret
testAdvanced ENDP
