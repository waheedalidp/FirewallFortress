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
    cmp bossAdds,0
    je sp_normal
    dec bossAdds
    xor di,di
    jmp sp_assigned
sp_normal:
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
    cmp bossScheduled,1
    je sp_advanced_count
    mov bossScheduled,1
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
    call spawnHealth
    mov enemyHP[bx],ax
    mov enemyMaxHP[bx],ax
    mov enemySupport[si],0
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
    call chooseRoute
    mov enemyPos[si],al
    mov lastEnemyPos[si],al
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
    cmp enemyPos[si],46
    jne me_branch2
    mov enemyPos[si],9
    jmp me_delay
me_branch2:
    cmp enemyPos[si],PATH_TOTAL
    jne me_endcheck
    mov enemyPos[si],28
me_endcheck:
    cmp enemyPos[si],PATH_LEN-1
    jne me_delay
    mov enemyHP[bx],0
    xor ax,ax
    mov al,typeDamage[di]
    cmp di,4
    jne me_server_damage
    mov ax,100
me_server_damage:
    call damageServer
    jmp me_next
me_delay:
    mov al,typeSpeed[di]
    cmp difficulty,1
    jne me_speed_hard
    inc al
    jmp me_speed_ok
me_speed_hard:
    cmp difficulty,2
    jne me_speed_ok
    cmp al,1
    jbe me_speed_ok
    dec al
me_speed_ok:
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

; DI type index, BX enemy word offset preserved. 80/100/130 percent HP.
spawnHealth PROC NEAR
    push bx
    push cx
    push dx
    xor ax,ax
    mov al,typeHP[di]
    cmp di,4
    jne sph_normal
    mov ax,500
sph_normal:
    mov cx,100
    cmp difficulty,1
    jne sph_hard
    mov cx,80
    jmp sph_scale
sph_hard:
    cmp difficulty,2
    jne sph_scale
    mov cx,130
sph_scale:
    mul cx
    mov cx,100
    div cx
    or ax,ax
    jnz sph_done
    inc ax
sph_done:
    pop dx
    pop cx
    pop bx
    ret
spawnHealth ENDP

; Routes share the same server and merge into the original indexed path.
chooseRoute PROC NEAR
    xor ax,ax
    cmp di,4
    je cr_done
    cmp wave,2
    jb cr_done
    mov al,spawned
    cmp wave,4
    jb cr_two
    xor ah,ah
    push bx
    mov bl,3
    div bl
    pop bx
    cmp ah,2
    je cr_third
    mov al,ah
    jmp cr_two
cr_third:
    mov al,46
    ret
cr_two:
    and al,1
    jz cr_done
    mov al,40
cr_done:
    ret
chooseRoute ENDP
