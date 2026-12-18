; Placement validates origin, path/occupancy, cost and pool capacity.
; CF=1 rejected. No mutation before every check succeeds.
deployDefense PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    cmp cursorX,20
    jae dd_fail
    cmp cursorY,10
    jae dd_fail
    cmp selected,1
    jb dd_fail
    cmp selected,DEF_TYPES
    ja dd_fail
    call cursorToCell
    xor ah,ah
    mov di,ax
    cmp board[di],0
    jne dd_fail
    xor bx,bx
    mov bl,selected
    dec bx
    shl bx,1
    mov dx,defCost[bx]
    cmp credits,dx
    jb dd_fail
    xor si,si
dd_slot:
    cmp si,DEF_MAX
    jae dd_fail
    cmp defType[si],0
    je dd_place
    inc si
    jmp dd_slot
dd_place:
    sub credits,dx
    mov al,selected
    mov board[di],al
    mov defType[si],al
    mov ax,di
    mov defCell[si],al
    mov defCool[si],0
    clc
    jmp dd_done
dd_fail:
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
    xor di,di
at_def:
    cmp di,DEF_MAX
    jae at_done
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
    xor bx,bx
    mov bl,enemyPos[si]
    cmp bx,PATH_LEN
    jae at_try_next
    mov ah,pathCells[bx]
    mov al,defCell[di]
    call cellDist2
    xor bx,bx
    mov bl,defType[di]
    dec bx
    shl bx,1
    cmp ax,defRange[bx]
    ja at_try_next
    mov dx,defDamage[bx]
    mov al,BYTE PTR defDelay[bx]
    mov defCool[di],al
    mov bx,si
    shl bx,1
    cmp dx,enemyHP[bx]
    jb at_hit
    mov enemyHP[bx],0
    mov ax,30
    call addCredits
    mov ax,50
    call addScore
    jmp at_next
at_hit:
    sub enemyHP[bx],dx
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
