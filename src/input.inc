; Poll BIOS keyboard and normalize Latin lowercase. AX=0 if no key.
pollKey PROC NEAR
    mov ah,01h
    int 16h
    jz pk_none
    xor ah,ah
    int 16h
    ret
pk_none:
    xor ax,ax
    ret
pollKey ENDP

; AX BIOS key: AL ASCII, AH scan. All screens use this dispatcher.
handleKey PROC NEAR
    cmp al,'a'
    jb hk_dispatch
    cmp al,'z'
    ja hk_dispatch
    sub al,20h
hk_dispatch:
    cmp al,'M'
    jne hk_state
    xor soundEnabled,1
    call speakerStop
    ret
hk_state:
    cmp state,STATE_MENU
    je hk_menu
    cmp state,STATE_HELP
    je hk_help
    cmp state,STATE_PLAY
    je hk_play
    cmp state,STATE_PAUSE
    je hk_pause
    jmp hk_end
hk_menu:
    cmp al,'D'
    jne hk_mode_key
    inc difficulty
    cmp difficulty,3
    jb hk_diff_done
    mov difficulty,0
hk_diff_done:
    ret
hk_mode_key:
    cmp al,'E'
    jne hk_menu_normal
    xor enhancedMode,1
    ret
hk_menu_normal:
    cmp al,27
    je hk_exit
    cmp ah,48h
    je hk_menu_up
    cmp al,'W'
    je hk_menu_up
    cmp ah,50h
    je hk_menu_down
    cmp al,'S'
    je hk_menu_down
    cmp al,13
    jne hk_ret
    cmp menuChoice,0
    jne hk_menu_notstart
    call resetGame
    ret
hk_menu_notstart:
    cmp menuChoice,1
    jne hk_exit
    mov state,STATE_HELP
    ret
hk_menu_up:
    cmp menuChoice,0
    jne hk_up_dec
    mov menuChoice,2
    ret
hk_up_dec:
    dec menuChoice
    ret
hk_menu_down:
    inc menuChoice
    cmp menuChoice,3
    jb hk_ret
    mov menuChoice,0
    ret
hk_help:
    cmp al,27
    je hk_to_menu
    cmp al,13
    je hk_to_menu
    ret
hk_play:
    cmp al,32
    jne hk_play_normal
    call launchWave
    ret
hk_play_normal:
    cmp al,27
    je hk_to_menu
    cmp al,'P'
    je hk_set_pause
    cmp al,13
    je hk_deploy
    cmp al,'U'
    jne hk_select
    call upgradeDefense
    jnc hk_upgrade_ok
    mov statusCode,8
    jmp hk_invalid
hk_upgrade_ok:
    mov statusCode,7
    mov ax,950
    call soundCue
    ret
hk_select:
    cmp al,'1'
    jb hk_moves
    cmp al,'3'
    jbe hk_slot_valid
    cmp enhancedMode,1
    jne hk_moves
    cmp al,'5'
    ja hk_moves
hk_slot_valid:
    sub al,'0'
    mov selected,al
    mov statusCode,0
    ret
hk_deploy:
    call deployDefense
    jc hk_invalid
    mov ax,1500
    call soundCue
    ret
hk_invalid:
    mov ax,4500
    call soundCue
    ret
hk_moves:
    cmp ah,4Bh
    je hk_left
    cmp al,'A'
    je hk_left
    cmp ah,4Dh
    je hk_right
    cmp al,'D'
    je hk_right
    cmp ah,48h
    je hk_up
    cmp al,'W'
    je hk_up
    cmp ah,50h
    je hk_down
    cmp al,'S'
    je hk_down
    ret
hk_left:
    cmp cursorX,0
    je hk_ret
    dec cursorX
    mov statusCode,0
    ret
hk_right:
    cmp cursorX,19
    jae hk_ret
    inc cursorX
    mov statusCode,0
    ret
hk_up:
    cmp cursorY,0
    je hk_ret
    dec cursorY
    mov statusCode,0
    ret
hk_down:
    cmp cursorY,9
    jae hk_ret
    inc cursorY
    mov statusCode,0
    ret
hk_set_pause:
    call speakerStop
    mov state,STATE_PAUSE
    ret
hk_pause:
    cmp al,27
    je hk_to_menu
    cmp al,'P'
    jne hk_ret
    mov state,STATE_PLAY
    call resetTimer
    ret
hk_end:
    cmp al,27
    je hk_to_menu
    cmp al,'X'
    je hk_exit
    cmp al,13
    jne hk_ret
    call resetGame
    ret
hk_to_menu:
    call speakerStop
    mov state,STATE_MENU
    mov menuChoice,0
    ret
hk_exit:
    call speakerStop
    mov state,STATE_EXIT
hk_ret:
    ret
handleKey ENDP
