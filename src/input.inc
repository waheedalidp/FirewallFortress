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
    cmp state,STATE_NAME
    jne hk_global
    jmp handleName
hk_global:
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
    cmp state,STATE_CONFIG
    jne hk_enc_test
    jmp handleConfig
hk_enc_test:
    cmp state,STATE_ENC
    jne hk_score_test
    jmp handleEncy
hk_score_test:
    cmp state,STATE_SCORES
    jne hk_settings_test
    jmp handleScores
hk_settings_test:
    cmp state,STATE_SETTINGS
    jne hk_final_state
    jmp handleSettings
hk_final_state:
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
    mov state,STATE_NAME
    ret
hk_menu_notstart:
    cmp menuChoice,1
    jne hk_menu_config
    mov state,STATE_HELP
    ret
hk_menu_config:
    cmp menuChoice,2
    jne hk_menu_ency
    mov state,STATE_CONFIG
    ret
hk_menu_ency:
    cmp menuChoice,3
    jne hk_menu_score
    mov state,STATE_ENC
    mov encyPage,0
    ret
hk_menu_score:
    cmp menuChoice,4
    jne hk_menu_settings
    mov scoreBack,STATE_MENU
    mov state,STATE_SCORES
    ret
hk_menu_settings:
    cmp menuChoice,5
    jne hk_exit
    mov state,STATE_SETTINGS
    ret
hk_menu_up:
    cmp menuChoice,0
    jne hk_up_dec
    mov menuChoice,6
    ret
hk_up_dec:
    dec menuChoice
    ret
hk_menu_down:
    inc menuChoice
    cmp menuChoice,7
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
    cmp sellPending,0
    je hk_sell_key
    mov sellPending,0
    mov statusCode,0
    cmp al,27
    je hk_to_menu
    cmp al,'Y'
    je sellConfirm
    ret
hk_sell_key:
    cmp al,'R'
    je sellRequest
    cmp al,32
    jne hk_play_normal
    call launchWave
    ret
hk_play_normal:
    cmp al,'I'
    jne hk_play_escape
    xor inspectFlag,1
    ret
hk_play_escape:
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
    call resetMatchClock
    ret
hk_end:
    cmp al,'S'
    jne hk_end_esc
    mov al,state
    mov scoreBack,al
    mov state,STATE_SCORES
    ret
hk_end_esc:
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

handleName PROC NEAR
    cmp al,27
    je hn_menu
    cmp al,13
    je hn_start
    cmp al,8
    je hn_backspace
    cmp al,' '
    je hn_append
    cmp al,'0'
    jb hn_done
    cmp al,'9'
    jbe hn_append
    cmp al,'A'
    jb hn_done
    cmp al,'Z'
    ja hn_done
hn_append:
    cmp al,32
    jne hn_valid
    cmp nameLength,0
    je hn_done
hn_valid:
    xor bx,bx
    mov bl,nameLength
    cmp bl,16
    jae hn_done
    mov playerName[bx],al
    inc nameLength
    mov playerName[bx+1],0
    ret
hn_backspace:
    cmp nameLength,0
    je hn_done
    dec nameLength
    xor bx,bx
    mov bl,nameLength
    mov playerName[bx],0
hn_done:
    ret
hn_start:
    cmp nameLength,0
    jne hn_launch
    mov playerName[0],'P'
    mov playerName[1],'L'
    mov playerName[2],'A'
    mov playerName[3],'Y'
    mov playerName[4],'E'
    mov playerName[5],'R'
    mov nameLength,6
hn_launch:
    call resetGame
    ret
hn_menu:
    mov state,STATE_MENU
    ret
handleName ENDP

handleConfig PROC NEAR
    cmp al,27
    je hc_back
    cmp al,13
    je hc_back
    cmp al,'E'
    jne hc_d
    xor enhancedMode,1
    ret
hc_d:
    cmp al,'D'
    jne hc_done
    inc difficulty
    cmp difficulty,3
    jb hc_done
    mov difficulty,0
hc_done:
    ret
hc_back:
    mov state,STATE_MENU
    ret
handleConfig ENDP

handleEncy PROC NEAR
    cmp al,27
    je he_back
    cmp ah,4Bh
    je he_prev
    cmp ah,4Dh
    je he_next
    cmp al,13
    je he_next
    ret
he_prev:
    cmp encyPage,0
    jne he_dec
    mov encyPage,9
    ret
he_dec:
    dec encyPage
    ret
he_next:
    inc encyPage
    cmp encyPage,10
    jb he_done
    mov encyPage,0
he_done:
    ret
he_back:
    mov state,STATE_MENU
    ret
handleEncy ENDP

handleScores PROC NEAR
    cmp al,27
    jne hs_mode
    mov al,scoreBack
    mov state,al
    ret
hs_mode:
    ; Result screen uses the actual match category; do not change it.
    cmp scoreBack,STATE_MENU
    jne hs_done
    cmp al,'E'
    jne hs_diff
    xor enhancedMode,1
    ret
hs_diff:
    cmp al,'D'
    jne hs_done
    inc difficulty
    cmp difficulty,3
    jb hs_done
    mov difficulty,0
hs_done:
    ret
handleScores ENDP

handleSettings PROC NEAR
    cmp al,27
    je hset_back
    cmp al,'K'
    jne hset_done
    xor shakeEnabled,1
hset_done:
    ret
hset_back:
    mov state,STATE_MENU
    ret
handleSettings ENDP
