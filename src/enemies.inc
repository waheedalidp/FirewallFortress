; Enemies active iff HP != 0. No out-of-range writes; full pool defers spawn.
spawnEnemy PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    xor si,si
sp_find:
    cmp si,ENEMY_MAX
    jae sp_done
    mov bx,si
    shl bx,1
    cmp enemyHP[bx],0
    je sp_slot
    inc si
    jmp sp_find
sp_slot:
    ; Wave 1 virus; wave 2 virus/worm; 3+ all 3 types.
    mov cl,wave
    cmp cl,3
    jbe sp_count
    mov cl,3
sp_count:
    cmp enhancedMode,1
    jne sp_choose
    cmp wave,5
    jne sp_advanced_count
    cmp remaining,1
    jne sp_advanced_count
    mov di,4
    jmp sp_assigned
sp_advanced_count:
    cmp wave,3
    jb sp_choose
    mov cl,4
sp_choose:
    mov al,spawned
    xor ah,ah
    div cl
    mov al,ah
    xor ah,ah
    mov di,ax
sp_assigned:
    mov al,typeHP[di]
    xor ah,ah
    mov enemyHP[bx],ax
    mov ax,di
    inc al
    mov enemyType[si],al
    mov enemyReveal[si],1
    cmp al,4
    jne sp_visible
    mov enemyReveal[si],0
sp_visible:
    mov enemySlow[si],0
    mov hitLife[si],0
    mov enemyPos[si],0
    mov lastEnemyPos[si],0
    mov enemyWait[si],1
    dec remaining
    inc spawned
    mov spawnDelay,3
sp_done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
spawnEnemy ENDP

moveEnemies PROC NEAR
    push ax
    push bx
    push si
    push di
    xor si,si
me_loop:
    cmp si,ENEMY_MAX
    jae me_done
    mov bx,si
    shl bx,1
    cmp enemyHP[bx],0
    je me_next
    mov al,enemyPos[si]
    mov lastEnemyPos[si],al
    cmp enemyWait[si],0
    je me_step
    dec enemyWait[si]
    jnz me_next
me_step:
    xor ax,ax
    mov al,enemyType[si]
    dec ax
    mov di,ax
    mov al,enemyPos[si]
    mov lastEnemyPos[si],al
    inc enemyPos[si]
    cmp enemyPos[si],PATH_LEN-1
    jb me_delay
    mov enemyHP[bx],0
    xor ax,ax
    mov al,typeDamage[di]
    call damageServer
    jmp me_next
me_delay:
    mov al,typeSpeed[di]
    call applyGateDelay
    cmp enemySlow[si],0
    je me_normal_delay
    add al,2
    cmp enemySlow[si],2
    jne me_normal_delay
    inc al
me_normal_delay:
    mov enemySlow[si],0
    mov enemyWait[si],al
me_next:
    inc si
    jmp me_loop
me_done:
    pop di
    pop si
    pop bx
    pop ax
    ret
moveEnemies ENDP

; AL=1 if any live enemy; BX preserved.
anyEnemy PROC NEAR
    push bx
    xor bx,bx
ae_loop:
    cmp bx,ENEMY_MAX*2
    jae ae_none
    cmp enemyHP[bx],0
    jne ae_yes
    add bx,2
    jmp ae_loop
ae_yes:
    mov al,1
    jmp ae_done
ae_none:
    xor al,al
ae_done:
    pop bx
    ret
anyEnemy ENDP
