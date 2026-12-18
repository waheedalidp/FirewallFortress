; Campaign utilities: all logic uses 8086 integer arithmetic.
; AL = highest unlocked defense slot in selected mode and wave.
maxDefense PROC NEAR
    mov al,2
    cmp wave,2
    jb md_done
    inc al
    cmp enhancedMode,1
    jne md_done
    cmp wave,3
    jb md_done
    inc al
    cmp wave,4
    jb md_done
    inc al
md_done:
    ret
maxDefense ENDP

; Actual earned rewards. Once per kill, plus a combo bonus each third kill.
rewardKill PROC NEAR
    push ax
    push bx
    push dx
    mov rewardLife[si],2
    mov al,defTarget[di]
    mov rewardCell[si],al
    xor bx,bx
    mov bl,enemyType[si]
    dec bx
    cmp bx,5
    jae rk_done
    shl bx,1
    inc killCounts[bx]
    inc totalKills
    mov ax,di
    shl ax,1
    push bx
    mov bx,ax
    inc defKills[bx]
    pop bx
    mov ax,killCredits[bx]
    push bx
    mov bx,si
    shl bx,1
    mov rewardAmount[bx],ax
    pop bx
    call addCredits
    mov ax,killScore[bx]
    call addScore
    inc comboCount
    mov ax,comboCount
    cmp ax,bestCombo
    jbe rk_combo
    mov bestCombo,ax
rk_combo:
    xor dx,dx
    mov bx,3
    div bx
    or dx,dx
    jnz rk_done
    mov ax,50
    call addScore
rk_done:
    pop dx
    pop bx
    pop ax
    ret
rewardKill ENDP

resetMatchClock PROC NEAR
    push ax
    push cx
    push dx
    xor ah,ah
    int 1Ah
    mov clockLow,dx
    mov clockHigh,cx
    pop dx
    pop cx
    pop ax
    ret
resetMatchClock ENDP

; Count BIOS elapsed ticks during actual play and planning, excluding pause.
; 18.2 Hz approximated as 182 ticks per 10 seconds using tenths of ticks.
; Large elapsed gaps and midnight rebase safely.
matchClockService PROC NEAR
    push ax
    push bx
    push cx
    push dx
    xor ah,ah
    int 1Ah
    mov ax,dx
    mov bx,cx
    sub ax,clockLow
    sbb bx,clockHigh
    mov clockLow,dx
    mov clockHigh,cx
    cmp state,STATE_PLAY
    jne mcs_done
    or bx,bx
    jnz mcs_done
    cmp ax,200
    ja mcs_done
    mov bx,10
    mul bx
    mov bx,ax
    add elapsedRemainder,bx
mcs_elapsed:
    cmp elapsedRemainder,182
    jb mcs_combat
    sub elapsedRemainder,182
    cmp elapsedSeconds,5999
    jae mcs_combat
    inc elapsedSeconds
    mov clockRepaint,1
    jmp mcs_elapsed
mcs_combat:
    cmp preparing,1
    je mcs_done
    add combatRemainder,bx
mcs_combat_loop:
    cmp combatRemainder,182
    jb mcs_done
    sub combatRemainder,182
    cmp combatSeconds,5999
    jae mcs_done
    inc combatSeconds
    jmp mcs_combat_loop
mcs_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
matchClockService ENDP

; Fixed benchmarks, separate boards by mode and difficulty. Integer floor.
; 40 score + 35 speed + 25 HP, bounded to 100.
computeRating PROC NEAR
    push ax
    push bx
    push cx
    push dx
    mov rating,0
    mov rankLetter,'F'
    cmp state,STATE_WIN
    jne crt_done
    mov bx,11700
    cmp enhancedMode,1
    jne crt_score
    mov bx,13250
crt_score:
    mov ax,score
    cmp ax,bx
    jbe crt_score_scale
    mov ax,bx
crt_score_scale:
    mov cx,40
    mul cx
    div bx
    mov rating,al
    mov bx,elapsedSeconds
    cmp bx,240
    ja crt_time_scale
    mov al,35
    jmp crt_time
crt_time_scale:
    mov ax,8400
    xor dx,dx
    div bx
crt_time:
    add rating,al
    mov ax,serverHP
    mov bx,4
    xor dx,dx
    div bx
    add rating,al
    mov al,'D'
    cmp rating,60
    jb crt_assign
    mov al,'C'
    cmp rating,70
    jb crt_assign
    mov al,'B'
    cmp rating,80
    jb crt_assign
    mov al,'A'
    cmp rating,90
    jb crt_assign
    mov al,'S'
crt_assign:
    mov rankLetter,al
crt_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
computeRating ENDP

; AX time seconds -> timerText MM:SS. 99:59 maximum.
formatTime PROC NEAR
    push ax
    push bx
    push cx
    push dx
    xor dx,dx
    mov bx,60
    div bx
    mov cx,dx
    mov bl,10
    div bl
    add ax,3030h
    mov WORD PTR timerText,ax
    mov ax,cx
    mov bl,10
    div bl
    add ax,3030h
    mov WORD PTR timerText+3,ax
    pop dx
    pop cx
    pop bx
    pop ax
    ret
formatTime ENDP

; Brief transition is purely presentation: no intermediate result screen.
startBanner PROC NEAR
    push ax
    push cx
    push dx
    mov bannerTicks,18
    xor ah,ah
    int 1Ah
    mov bannerClock,dx
    mov ax,1800
    cmp wave,5
    jne sbn_sound
    cmp enhancedMode,1
    jne sbn_sound
    mov ax,3500
sbn_sound:
    call soundCue
    pop dx
    pop cx
    pop ax
    ret
startBanner ENDP

; CF=1 for a redraw when animation or clock changes.
bannerService PROC NEAR
    push ax
    push cx
    push dx
    cmp clockRepaint,0
    je bns_time
    mov clockRepaint,0
    stc
    jmp bns_done
bns_time:
    cmp bannerTicks,0
    je bns_no
    xor ah,ah
    int 1Ah
    cmp dx,bannerClock
    je bns_no
    mov bannerClock,dx
    dec bannerTicks
    stc
    jmp bns_done
bns_no:
    clc
bns_done:
    pop dx
    pop cx
    pop ax
    ret
bannerService ENDP
