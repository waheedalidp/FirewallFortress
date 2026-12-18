; Rendering layer. Reads game state; no game mutations.
; AX integer -> numberBuf, five decimal characters.
formatWord PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push di
    mov di,OFFSET numberBuf+4
    mov bx,10
    mov cx,5
fw_next:
    xor dx,dx
    div bx
    add dl,'0'
    mov [di],dl
    dec di
    loop fw_next
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    ret
formatWord ENDP

; AX value, CX x, DX y, BL color.
drawValue PROC NEAR
    push ax
    push si
    call formatWord
    mov ax,cx
    mov si,OFFSET numberBuf
    call gfxText
    pop si
    pop ax
    ret
drawValue ENDP

; 2x uppercase title font using the existing original glyph table.
drawLarge PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
dl_next:
    mov bh,[si]
    or bh,bh
    jz dl_done
    cmp bh,'A'
    jb dl_skipchar
    cmp bh,'Z'
    ja dl_skipchar
    xor cx,cx
    mov cl,bh
    sub cl,'A'
    mov di,cx
    shl di,1
    shl di,1
    shl di,1
    sub di,cx
    add di,OFFSET gfxFont
    push ax
    push dx
    mov bp,7
dl_row:
    mov bh,[di]
    mov cx,5
dl_col:
    test bh,10h
    jz dl_empty
    push cx
    push si
    mov cx,2
    mov si,2
    call gfxFillRect
    pop si
    pop cx
dl_empty:
    shl bh,1
    add ax,2
    loop dl_col
    sub ax,10
    add dx,2
    inc di
    dec bp
    jnz dl_row
    pop dx
    pop ax
dl_skipchar:
    add ax,12
    inc si
    jmp dl_next
dl_done:
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
drawLarge ENDP

drawMenu PROC NEAR
    mov bl,C_BG
    call gfxClear
    FF_RECT 0,0,320,3,C_CYAN
    FF_RECT 0,170,320,30,C_NAVY
    FF_RECT 151,9,18,18,C_BLUE
    FF_SPRITE 156,14,spriteFirewall
    mov ax,112
    mov dx,34
    mov si,OFFSET title1
    mov bl,C_CYAN
    call drawLarge
    mov ax,112
    mov dx,53
    mov si,OFFSET title2
    mov bl,C_ORANGE
    call drawLarge
    FF_TEXT 88,75,tagLine,C_WHITE
    cmp enhancedMode,1
    jne dm_core_mode
    FF_TEXT 91,84,modeAdvanced,C_GREEN
    jmp dm_mode_done
dm_core_mode:
    FF_TEXT 100,84,modeCore,C_GRAY
dm_mode_done:
    FF_TEXT 8,43,bestLabel,C_CYAN
    call currentBest
    mov cx,8
    mov dx,54
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 260,43,soundLabel,C_CYAN
    cmp soundEnabled,1
    jne dm_sound_off
    FF_TEXT 260,54,soundOn,C_GREEN
    jmp dm_sound_done
dm_sound_off:
    FF_TEXT 260,54,soundOff,C_GRAY
dm_sound_done:
    FF_RECT 86,92,148,62,C_NAVY
    mov al,menuChoice
    cmp al,0
    jne dm_second
    FF_RECT 89,95,142,15,C_GRID
    jmp dm_labels
dm_second:
    cmp al,1
    jne dm_third
    FF_RECT 89,115,142,15,C_GRID
    jmp dm_labels
dm_third:
    FF_RECT 89,135,142,15,C_GRID
dm_labels:
    FF_TEXT 130,99,menuStart,C_YELLOW
    FF_TEXT 124,119,menuHelp,C_WHITE
    FF_TEXT 127,139,menuExit,C_WHITE
    FF_TEXT 91,158,keyMenu,C_GRAY
    FF_SPRITE 25,177,spriteVirus
    FF_SPRITE 44,177,spriteWorm
    FF_SPRITE 63,177,spriteTrojan
    FF_SPRITE 244,177,spriteFirewall
    FF_SPRITE 263,177,spriteAntivirus
    FF_SPRITE 282,177,spriteIPS
    FF_TEXT 60,192,brand,C_GRAY
    ret
drawMenu ENDP

drawHelp PROC NEAR
    mov bl,C_BG
    call gfxClear
    FF_RECT 0,0,320,18,C_NAVY
    FF_TEXT 113,5,helpTitle,C_CYAN
    FF_TEXT 8,28,help1,C_WHITE
    FF_TEXT 8,44,help2,C_WHITE
    FF_TEXT 8,60,help3,C_YELLOW
    FF_TEXT 8,76,help4,C_YELLOW
    FF_TEXT 8,92,help5,C_GREEN
    FF_TEXT 8,108,help6,C_WHITE
    FF_TEXT 8,124,help7,C_WHITE
    FF_TEXT 8,140,help8,C_ORANGE
    FF_SPRITE 26,154,spriteVirus
    FF_SPRITE 40,154,spriteWorm
    FF_SPRITE 54,154,spriteTrojan
    FF_SPRITE 244,154,spriteFirewall
    FF_SPRITE 258,154,spriteAntivirus
    FF_SPRITE 272,154,spriteIPS
    FF_TEXT 8,166,helpAdvanced,C_GREEN
    FF_RECT 0,178,320,22,C_NAVY
    FF_TEXT 8,181,helpUpgrade,C_YELLOW
    FF_TEXT 100,191,helpBack,C_CYAN
    ret
drawHelp ENDP

drawGame PROC NEAR
    mov bl,C_BG
    call gfxClear
    call checkPlacement
    mov previewResult,al
    ; 20 by 10 board, actual route array, not a painted preview.
    mov bp,16
dg_v:
    mov ax,bp
    mov dx,16
    mov cx,1
    mov si,160
    mov bl,C_GRID
    call gfxFillRect
    add bp,16
    cmp bp,320
    jb dg_v
    mov bp,32
dg_h:
    xor ax,ax
    mov dx,bp
    mov cx,320
    mov si,1
    mov bl,C_GRID
    call gfxFillRect
    add bp,16
    cmp bp,176
    jb dg_h
    xor di,di
dg_path:
    cmp di,PATH_LEN
    jae dg_def_begin
    mov al,pathCells[di]
    call cellToPixel
    mov cx,16
    mov si,16
    mov bl,C_PATH
    call gfxFillRect
    add ax,6
    add dx,6
    mov cx,4
    mov si,4
    mov bl,C_PATH_EDGE
    mov bx,di
    and bx,1
    cmp bl,0
    jne dg_path_dim
    mov bl,C_CYAN
    jmp dg_path_paint
dg_path_dim:
    mov bl,C_PATH_EDGE
dg_path_paint:
    call gfxFillRect
    inc di
    jmp dg_path
dg_def_begin:
    call drawRangePreview
    call drawAllGates
    xor di,di
dg_def:
    cmp di,DEF_MAX
    jae dg_enemy_begin
    cmp defType[di],0
    je dg_def_next
    mov al,defCell[di]
    call cellToPixel
    add ax,4
    add dx,4
    cmp defType[di],1
    jne dg_def_av
    mov si,OFFSET spriteFirewall
    jmp dg_def_sprite
dg_def_av:
    cmp defType[di],2
    jne dg_def_ips
    mov si,OFFSET spriteAntivirus
    jmp dg_def_sprite
dg_def_ips:
    cmp defType[di],3
    jne dg_def_ids
    mov si,OFFSET spriteIPS
    jmp dg_def_sprite
dg_def_ids:
    cmp defType[di],4
    jne dg_def_honey
    mov si,OFFSET spriteIDS
    jmp dg_def_sprite
dg_def_honey:
    mov si,OFFSET spriteHoney
dg_def_sprite:
    call gfxSprite8
    cmp defFlash[di],0
    je dg_no_flash
    push ax
    push dx
    ; Actual-target beam/tracer followed by muzzle and impact sparks.
    call drawAttackRay
    sub ax,2
    sub dx,2
    mov cx,3
    mov si,3
    mov bl,C_YELLOW
    call gfxFillRect
    mov al,defTarget[di]
    call cellToPixel
    add ax,12
    add dx,4
    mov cx,3
    mov si,3
    mov bl,C_ORANGE
    call gfxFillRect
    pop dx
    pop ax
dg_no_flash:
    cmp defLevel[di],2
    jne dg_def_next
    sub dx,2
    mov cx,8
    mov si,1
    mov bl,C_YELLOW
    call gfxFillRect
dg_def_next:
    inc di
    jmp dg_def
dg_enemy_begin:
    xor di,di
dg_enemy:
    cmp di,ENEMY_MAX
    jae dg_server
    mov bx,di
    shl bx,1
    cmp enemyHP[bx],0
    je dg_enemy_next
    cmp enemyReveal[di],0
    je dg_enemy_next
    xor bx,bx
    mov bl,enemyPos[di]
    cmp bx,PATH_LEN
    jae dg_enemy_next
    mov al,pathCells[bx]
    call cellToPixel
    add ax,4
    add dx,4
    cmp enemyType[di],1
    jne dg_enemy_worm
    mov si,OFFSET spriteVirus
    jmp dg_enemy_sprite
dg_enemy_worm:
    cmp enemyType[di],2
    jne dg_enemy_trojan
    mov si,OFFSET spriteWorm
    jmp dg_enemy_sprite
dg_enemy_trojan:
    cmp enemyType[di],3
    jne dg_enemy_spy
    mov si,OFFSET spriteTrojan
    jmp dg_enemy_sprite
dg_enemy_spy:
    cmp enemyType[di],4
    jne dg_enemy_boss
    mov si,OFFSET spriteSpy
    jmp dg_enemy_sprite
dg_enemy_boss:
    mov si,OFFSET spriteBoss
dg_enemy_sprite:
    call gfxSprite8
    sub dx,2
    mov cx,8
    mov si,1
    mov bl,C_DARKRED
    call gfxFillRect
    mov bx,di
    shl bx,1
    mov cx,enemyHP[bx]
    cmp cx,8
    jbe dg_enemy_bar
    mov cx,8
dg_enemy_bar:
    mov bl,C_GREEN
    call gfxFillRect
dg_enemy_next:
    inc di
    jmp dg_enemy
dg_server:
    FF_RECT 305,65,14,14,C_DARKGREEN
    FF_RECT 307,67,10,3,C_GREEN
    FF_RECT 307,72,10,3,C_GREEN
    ; Green cursor means affordable free cell; red means blocked or unavailable.
    call cursorToCell
    call cellToPixel
    mov bp,ax
    mov cx,16
    mov si,1
    mov bl,C_GREEN
    cmp previewResult,0
    je dg_cursor_color
    mov bl,C_RED
dg_cursor_color:
    call gfxFillRect
    add dx,15
    call gfxFillRect
    sub dx,15
    mov cx,1
    mov si,16
    call gfxFillRect
    mov ax,bp
    add ax,15
    call gfxFillRect
    ; HUD and actual state values.
    FF_RECT 0,0,320,15,C_NAVY
    FF_RECT 0,15,320,1,C_CYAN
    FF_TEXT 3,4,hudScore,C_CYAN
    mov ax,score
    mov cx,37
    mov dx,4
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 80,4,hudHP,C_WHITE
    FF_RECT 96,3,54,9,C_GRAY
    FF_RECT 97,4,52,7,C_DARKRED
    mov cx,serverHP
    shr cx,1
    mov ax,97
    mov dx,4
    mov si,7
    mov bl,C_GREEN
    call gfxFillRect
    mov ax,serverHP
    mov cx,108
    mov dx,4
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 154,4,hudWave,C_CYAN
    mov bh,wave
    add bh,'0'
    mov ax,180
    mov dx,4
    mov bl,C_WHITE
    call gfxGlyph
    cmp preparing,1
    jne dg_live
    FF_TEXT 195,4,hudBuild,C_GREEN
    jmp dg_mode_label_done
dg_live:
    FF_TEXT 195,4,hudLive,C_ORANGE
dg_mode_label_done:
    FF_TEXT 234,4,hudCR,C_YELLOW
    mov ax,credits
    mov cx,253
    mov dx,4
    mov bl,C_YELLOW
    call drawValue
    ; Selected slot highlight.
    FF_RECT 0,176,320,24,C_NAVY
    FF_RECT 0,176,320,1,C_CYAN
    cmp enhancedMode,1
    jne dg_core_slots
    call drawAdvancedSlots
    call drawFooter
    ret
dg_core_slots:
    FF_RECT 2,178,104,12,C_GRID
    FF_RECT 108,178,104,12,C_GRID
    FF_RECT 214,178,104,12,C_GRID
    cmp selected,1
    jne dg_sel2
    FF_RECT 2,178,104,1,C_YELLOW
    jmp dg_labels
dg_sel2:
    cmp selected,2
    jne dg_sel3
    FF_RECT 108,178,104,1,C_YELLOW
    jmp dg_labels
dg_sel3:
    FF_RECT 214,178,104,1,C_YELLOW
dg_labels:
    FF_TEXT 6,181,gameFW,C_YELLOW
    FF_TEXT 112,181,gameAV,C_GREEN
    FF_TEXT 218,181,gameIPS,C_CYAN
    call drawFooter
    ret
drawGame ENDP

drawState PROC NEAR
    call composeState
    call gfxPresent
    ret
drawState ENDP

composeState PROC NEAR
    cmp state,STATE_MENU
    jne dr_help
    call drawMenu
    ret
dr_help:
    cmp state,STATE_HELP
    jne dr_game
    call drawHelp
    ret
dr_game:
    call drawGame
    cmp state,STATE_PAUSE
    jne dr_lose
    FF_RECT 78,77,164,44,C_CYAN
    FF_RECT 79,78,162,42,C_NAVY
    FF_TEXT 142,86,pauseTitle,C_YELLOW
    FF_TEXT 104,105,pauseHelp,C_WHITE
    ret
dr_lose:
    cmp state,STATE_LOSE
    je dr_final
    cmp state,STATE_WIN
    jne dr_done
dr_final:
    FF_RECT 62,53,196,94,C_RED
    cmp state,STATE_WIN
    jne dr_loss_border
    FF_RECT 62,53,196,94,C_GREEN
dr_loss_border:
    FF_RECT 63,54,194,92,C_NAVY
    cmp state,STATE_WIN
    jne dr_loss_title
    FF_TEXT 118,63,winTitle,C_GREEN
    jmp dr_final_score
dr_loss_title:
    FF_TEXT 115,63,loseTitle,C_RED
dr_final_score:
    FF_TEXT 109,83,finalScore,C_CYAN
    mov ax,score
    mov cx,145
    mov dx,96
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 78,115,endHelp,C_YELLOW
    FF_TEXT 123,132,endExit,C_WHITE
    FF_TEXT 70,96,bestLabel,C_CYAN
    call currentBest
    mov cx,100
    mov dx,96
    mov bl,C_YELLOW
    call drawValue
dr_done:
    ret
composeState ENDP

drawAdvancedSlots PROC NEAR
    FF_RECT 1,178,62,12,C_GRID
    FF_RECT 65,178,62,12,C_GRID
    FF_RECT 129,178,62,12,C_GRID
    FF_RECT 193,178,62,12,C_GRID
    FF_RECT 257,178,62,12,C_GRID
    xor ax,ax
    mov al,selected
    dec ax
    mov cl,6
    shl ax,cl
    inc ax
    mov dx,178
    mov cx,62
    mov si,1
    mov bl,C_YELLOW
    call gfxFillRect
    FF_TEXT 3,181,aFW,C_YELLOW
    FF_TEXT 67,181,aAV,C_GREEN
    FF_TEXT 131,181,aIPS,C_CYAN
    FF_TEXT 195,181,aIDS,C_PURPLE
    FF_TEXT 259,181,aHoney,C_ORANGE
    ret
drawAdvancedSlots ENDP

; During build time, highlight only route cells within the chosen tower range.
; This uses the actual squared-distance function and the same placement gate.
drawRangePreview PROC NEAR
    cmp preparing,1
    jne rp_done
    cmp previewResult,0
    jne rp_done
    push bp
    push di
    push bx
    xor bx,bx
    mov bl,selected
    dec bx
    shl bx,1
    mov bp,defRange[bx]
    xor di,di
rp_loop:
    cmp di,PATH_LEN
    jae rp_pop
    call cursorToCell
    mov ah,pathCells[di]
    call cellDist2
    cmp ax,bp
    ja rp_next
    mov al,pathCells[di]
    call cellToPixel
    add ax,11
    add dx,11
    mov cx,3
    mov si,3
    mov bl,C_YELLOW
    call gfxFillRect
rp_next:
    inc di
    jmp rp_loop
rp_pop:
    pop bx
    pop di
    pop bp
rp_done:
    ret
drawRangePreview ENDP

; Persistent context-sensitive message and separate action prompt.
drawFooter PROC NEAR
    mov al,statusCode
    or al,al
    jnz df_select
    mov al,previewResult
df_select:
    mov bl,C_GRAY
    cmp al,9
    jne df_normal
    mov si,OFFSET hintNoGate
    mov bl,C_RED
    jmp df_draw
df_normal:
    cmp al,1
    jne df_occ
    mov si,OFFSET hintRoad
    mov bl,C_RED
    jmp df_draw
df_occ:
    cmp al,2
    jne df_money
    mov si,OFFSET hintOccupiedCore
    cmp enhancedMode,1
    jne df_occ_color
    mov si,OFFSET hintOccupied
df_occ_color:
    mov bl,C_ORANGE
    jmp df_draw
df_money:
    cmp al,3
    jne df_full
    mov si,OFFSET hintMoney
    mov bl,C_ORANGE
    jmp df_draw
df_full:
    cmp al,4
    jne df_invalid
    mov si,OFFSET hintFull
    jmp df_draw
df_invalid:
    cmp al,5
    jne df_placed
    mov si,OFFSET hintInvalid
    mov bl,C_RED
    jmp df_draw
df_placed:
    cmp al,6
    jne df_upgrade
    mov si,OFFSET hintPlaced
    cmp selected,1
    jne df_placed_color
    mov si,OFFSET hintGatePlaced
df_placed_color:
    mov bl,C_GREEN
    jmp df_draw
df_upgrade:
    cmp al,7
    jne df_noupgrade
    mov si,OFFSET hintUpgrade
    mov bl,C_GREEN
    jmp df_draw
df_noupgrade:
    cmp al,8
    jne df_default
    mov si,OFFSET hintNoUpgrade
    mov bl,C_ORANGE
    jmp df_draw
df_default:
    mov si,OFFSET hintFirewall
    cmp selected,1
    je df_draw
    mov si,OFFSET hintAV
    cmp selected,2
    je df_draw
    mov si,OFFSET hintIPS
    cmp selected,3
    je df_draw
    mov si,OFFSET hintIDS
    cmp selected,4
    je df_draw
    mov si,OFFSET hintHoney
df_draw:
    mov ax,4
    mov dx,192
    call gfxText
    cmp preparing,1
    jne df_live
    FF_TEXT 240,192,spacePrompt,C_YELLOW
    ret
df_live:
    FF_TEXT 240,192,livePrompt,C_CYAN
    ret
drawFooter ENDP
