; Check selected cell without modifying game state.
; AL=0 valid, 1 route, 2 occupied, 3 cost, 4 pool full, 5 invalid.
; Success returns DI=cell SI=free record DX=cost; BX scratch.
checkPlacement PROC NEAR
    mov al,5
    cmp cursorX,20
    jae cp_fail
    cmp cursorY,10
    jae cp_fail
    cmp selected,1
    jb cp_fail
    cmp selected,DEF_TYPES
    ja cp_fail
    call maxDefense
    cmp selected,al
    jbe cp_unlocked
    mov al,10
    jmp cp_fail
cp_unlocked:
    mov al,5
    cmp enhancedMode,1
    je cp_type_ok
    cmp selected,3
    ja cp_fail
cp_type_ok:
    call cursorToCell
    xor ah,ah
    mov di,ax
    mov al,1
    cmp board[di],0FFh
    je cp_fail
    mov al,2
    cmp board[di],0
    jne cp_fail
    xor bx,bx
    mov bl,selected
    dec bx
    shl bx,1
    mov dx,defCost[bx]
    mov al,3
    cmp credits,dx
    jb cp_fail
    cmp selected,1
    jne cp_find_slot
    call findGate
    jnc cp_find_slot
    mov al,9
    jmp cp_fail
cp_find_slot:
    xor si,si
    mov al,4
cp_slot:
    cmp si,DEF_MAX
    jae cp_fail
    cmp defType[si],0
    je cp_ok
    inc si
    jmp cp_slot
cp_ok:
    xor al,al
    clc
    ret
cp_fail:
    stc
    ret
checkPlacement ENDP

deployDefense PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    call checkPlacement
    jc dd_fail
    sub credits,dx
    add creditsSpent,dx
    inc deployedCount
    mov al,selected
    mov board[di],al
    mov defType[si],al
    mov ax,di
    mov defCell[si],al
    mov defCool[si],0
    mov defLevel[si],1
    mov placedLife[si],4
    mov defGate[si],0
    cmp selected,1
    jne dd_status
    call findGate
    mov defGate[si],al
dd_status:
    mov statusCode,6
    clc
    jmp dd_done
dd_fail:
    mov statusCode,al
    stc
dd_done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
deployDefense ENDP

; Each defense checks a live enemy within squared range, then fires once.
attackEnemies PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    call revealEnemies
    xor di,di
at_def:
    cmp di,DEF_MAX
    jae at_done
    mov defFlash[di],0
    cmp defType[di],0
    je at_next
    cmp defCool[di],0
    je at_scan
    dec defCool[di]
    jnz at_next
at_scan:
    xor si,si
at_enemy:
    cmp si,ENEMY_MAX
    jae at_next
    mov bx,si
    shl bx,1
    cmp enemyHP[bx],0
    je at_try_next
    cmp enemyReveal[si],0
    je at_try_next
    xor bx,bx
    mov bl,enemyPos[si]
    cmp bx,PATH_TOTAL
    jae at_try_next
    mov ah,pathCells[bx]
    mov al,defCell[di]
    call cellDist2
    xor bx,bx
    mov bl,defType[di]
    dec bx
    shl bx,1
    mov cx,defRange[bx]
    cmp defLevel[di],2
    jne at_base_range
    add cx,4
at_base_range:
    cmp ax,cx
    ja at_try_next
    ; Record the actual target cell for one simulation tick of visual feedback.
    push bx
    xor bx,bx
    mov bl,enemyPos[si]
    mov al,pathCells[bx]
    mov defTarget[di],al
    mov defFlash[di],1
    mov ax,si
    mov shotEnemy[di],al
    pop bx
    cmp defType[di],5
    jne at_damage
    mov al,defLevel[di]
    mov enemySlow[si],al
    test enemySupport[si],4
    jnz at_honey_paid
    or enemySupport[si],4
    mov ax,10
    call addCredits
at_honey_paid:
    mov al,BYTE PTR defDelay[bx]
    mov defCool[di],al
    jmp at_next
at_damage:
    mov dx,defDamage[bx]
    cmp defType[di],2
    jne at_check_level
    cmp enemyType[si],1
    jne at_check_level
    add dx,2
at_check_level:
    cmp defLevel[di],2
    jne at_base_damage
    inc dx
at_base_damage:
    mov al,BYTE PTR defDelay[bx]
    mov defCool[di],al
    mov bx,si
    shl bx,1
    cmp enemyType[si],5
    jne at_compare
    ; Periodic armor only after half health.
    mov ax,enemyMaxHP[bx]
    shr ax,1
    cmp enemyHP[bx],ax
    ja at_compare
    cmp animationFrame,1
    jne at_compare
    shr dx,1
    jnz at_compare
    inc dx
at_compare:
    cmp dx,enemyHP[bx]
    jb at_hit
    mov enemyHP[bx],0
    call rewardKill
    cmp enemyType[si],5
    jne at_cue
    mov bossDefeated,1
at_cue:
    mov ax,1050
    call soundCue
    jmp at_next
at_hit:
    sub enemyHP[bx],dx
    cmp enemyType[si],5
    jne at_hit_visual
    cmp bossReinforced,1
    je at_hit_visual
    mov ax,enemyMaxHP[bx]
    shr ax,1
    cmp enemyHP[bx],ax
    ja at_hit_visual
    mov bossReinforced,1
    mov bossAdds,3
    add remaining,3
at_hit_visual:
    mov hitLife[si],1
    mov hitDamage[si],dl
    cmp soundActive,1
    je at_next
    mov ax,2200
    cmp defType[di],2
    jne at_sound
    mov ax,750
at_sound:
    call soundCue
    jmp at_next
at_try_next:
    inc si
    jmp at_enemy
at_next:
    inc di
    jmp at_def
at_done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
attackEnemies ENDP

; Reveal hidden enemies in every IDS range, independent of firing cooldown.
revealEnemies PROC NEAR
    push ax
    push bx
    push cx
    push si
    push di
    xor di,di
re_def:
    cmp di,DEF_MAX
    jae re_done
    cmp defType[di],4
    jne re_next_def
    xor si,si
re_enemy:
    cmp si,ENEMY_MAX
    jae re_next_def
    cmp enemyReveal[si],0
    jne re_next_enemy
    mov bx,si
    shl bx,1
    cmp enemyHP[bx],0
    je re_next_enemy
    xor bx,bx
    mov bl,enemyPos[si]
    cmp bx,PATH_TOTAL
    jae re_next_enemy
    mov ah,pathCells[bx]
    mov al,defCell[di]
    call cellDist2
    mov cx,25
    cmp defLevel[di],2
    jne re_range
    add cx,4
re_range:
    cmp ax,cx
    ja re_next_enemy
    mov enemyReveal[si],1
    test enemySupport[si],2
    jnz re_next_enemy
    or enemySupport[si],2
    mov ax,15
    call addCredits
re_next_enemy:
    inc si
    jmp re_enemy
re_next_def:
    inc di
    jmp re_def
re_done:
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    ret
revealEnemies ENDP

; Upgrade one placed tower from level 1 to 2, cost 75 credits.
upgradeDefense PROC NEAR
    push ax
    push bx
    push si
    cmp enhancedMode,1
    jne ud_fail
    cmp wave,4
    jb ud_fail
    cmp credits,75
    jb ud_fail
    cmp cursorX,20
    jae ud_fail
    cmp cursorY,10
    jae ud_fail
    call cursorToCell
    xor ah,ah
    mov bx,ax
    cmp board[bx],0
    je ud_fail
    cmp board[bx],0FFh
    je ud_fail
    xor si,si
ud_find:
    cmp si,DEF_MAX
    jae ud_fail
    cmp defType[si],0
    je ud_next
    cmp defCell[si],al
    jne ud_next
    cmp defLevel[si],1
    jne ud_fail
    sub credits,75
    add creditsSpent,75
    inc upgradeCount
    mov defLevel[si],2
    clc
    jmp ud_done
ud_next:
    inc si
    jmp ud_find
ud_fail:
    stc
ud_done:
    pop si
    pop bx
    pop ax
    ret
upgradeDefense ENDP

; R quotes the tower under the cursor. Only Y commits the sale.
sellRequest:
    mov inspectFlag,0
    call cursorToCell
    xor si,si
sr_loop:
    cmp si,DEF_MAX
    jae sr_empty
    cmp defType[si],0
    je sr_next
    cmp defCell[si],al
    je sr_found
sr_next:
    inc si
    jmp sr_loop
sr_empty:
    mov statusCode,12
    ret
sr_found:
    mov ax,si
    inc al
    mov sellPending,al
    xor bx,bx
    mov bl,defType[si]
    dec bx
    shl bx,1
    mov ax,defCost[bx]
    cmp defLevel[si],2
    jne sr_rate
    add ax,75
sr_rate:
    cmp preparing,1
    je sr_quote
    mov bx,7
    mul bx
    mov bx,10
    div bx
sr_quote:
    mov sellPrice,ax
    call formatWord
    mov ax,WORD PTR numberBuf+2
    mov WORD PTR sellAsk+9,ax
    mov WORD PTR sellDone+8,ax
    mov al,numberBuf+4
    mov sellAsk+11,al
    mov sellDone+10,al
    ret
sellConfirm:
    call cursorToCell
    xor si,si
sc_loop:
    cmp si,DEF_MAX
    jae sr_empty
    cmp defType[si],0
    je sc_next
    cmp defCell[si],al
    je sc_found
sc_next:
    inc si
    jmp sc_loop
sc_found:
    xor ah,ah
    mov di,ax
    mov board[di],0
    mov defType[si],0
    mov defCell[si],0
    mov defLevel[si],0
    mov defGate[si],0
    mov defCool[si],0
    mov defFlash[si],0
    mov defTarget[si],0
    mov shotEnemy[si],0
    mov placedLife[si],0
    shl si,1
    mov defKills[si],0
    mov ax,sellPrice
    add credits,ax
    jnc sc_ok
    mov credits,65535
sc_ok:
    sub creditsSpent,ax
    mov statusCode,11
    ret
