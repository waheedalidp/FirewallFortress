; Additional screens are assembled using the same bounded font and sprite API.
drawModeText PROC NEAR
    mov si,OFFSET modeShortCore
    cmp enhancedMode,1
    jne dmt_mode
    mov si,OFFSET modeShortAdv
dmt_mode:
    mov ax,4
    mov dx,15
    mov bl,C_CYAN
    call gfxText
    xor bx,bx
    mov bl,difficulty
    shl bx,1
    mov si,difficultyNames[bx]
    mov ax,4
    mov dx,26
    mov bl,C_YELLOW
    call gfxText
    ret
drawModeText ENDP

screenBase PROC NEAR
    mov bl,C_BG
    call gfxClear
    FF_RECT 0,0,320,3,C_CYAN
    FF_RECT 4,7,312,186,C_NAVY
    FF_RECT 7,10,306,180,C_BG
    FF_RECT 0,196,320,4,C_CYAN
    ret
screenBase ENDP

drawConfig PROC NEAR
    call screenBase
    FF_TEXT 100,18,cfgTitle,C_CYAN
    FF_TEXT 24,55,cfgMode,C_WHITE
    FF_TEXT 24,98,cfgDiff,C_WHITE
    mov si,OFFSET modeShortCore
    cmp enhancedMode,1
    jne dc_mode
    mov si,OFFSET modeShortAdv
dc_mode:
    mov ax,172
    mov dx,55
    mov bl,C_GREEN
    call gfxText
    xor bx,bx
    mov bl,difficulty
    shl bx,1
    mov si,difficultyNames[bx]
    mov ax,172
    mov dx,98
    mov bl,C_YELLOW
    call gfxText
    FF_TEXT 80,174,cfgBack,C_GRAY
    ret
drawConfig ENDP

drawName PROC NEAR
    call screenBase
    FF_TEXT 105,28,nameTitle,C_CYAN
    FF_RECT 80,65,160,28,C_GRID
    FF_TEXT 94,75,playerName,C_YELLOW
    FF_TEXT 80,120,nameHint,C_WHITE
    FF_TEXT 70,145,nameHint2,C_GRAY
    ret
drawName ENDP

drawSettings PROC NEAR
    call screenBase
    FF_TEXT 135,18,setTitle,C_CYAN
    FF_TEXT 30,55,setShake,C_WHITE
    mov si,OFFSET soundOff
    cmp shakeEnabled,1
    jne ds_shake
    mov si,OFFSET soundOn
ds_shake:
    mov ax,200
    mov dx,55
    mov bl,C_GREEN
    call gfxText
    FF_TEXT 30,90,setSound,C_WHITE
    mov si,OFFSET soundOff
    cmp soundEnabled,1
    jne ds_audio
    mov si,OFFSET soundOn
ds_audio:
    mov ax,200
    mov dx,90
    mov bl,C_GREEN
    call gfxText
    FF_TEXT 80,174,cfgBack,C_GRAY
    ret
drawSettings ENDP

drawEncy PROC NEAR
    call screenBase
    FF_TEXT 80,18,encyTitle,C_CYAN
    xor di,di
    mov dl,encyPage
    mov di,dx
    and di,00FFh
    shl di,1
    mov si,encyNames[di]
    mov ax,30
    mov dx,45
    mov bl,C_YELLOW
    call gfxText
    mov si,encyArt[di]
    mov ax,260
    mov dx,42
    mov cx,12
    call artBlit
    FF_TEXT 20,64,encyReal,C_GREEN
    mov si,encyRealPtrs[di]
    mov ax,20
    mov dx,78
    mov bl,C_WHITE
    call gfxText
    FF_TEXT 20,98,encyGame,C_CYAN
    mov si,encyGamePtrs[di]
    mov ax,20
    mov dx,112
    mov bl,C_WHITE
    call gfxText
    cmp di,10
    jae de_def
    FF_TEXT 20,137,encyReward,C_GREEN
    mov ax,killCredits[di]
    jmp de_value
de_def:
    FF_TEXT 20,137,encyCost,C_GREEN
    mov bx,di
    sub bx,10
    mov ax,defCost[bx]
de_value:
    mov cx,100
    mov dx,137
    mov bl,C_YELLOW
    call drawValue
    FF_TEXT 20,158,encyNote,C_GRAY
    FF_TEXT 20,176,encyBack,C_CYAN
    ret
drawEncy ENDP

drawLeaderboard PROC NEAR
    call screenBase
    FF_TEXT 90,18,rankTitle,C_YELLOW
    call drawModeText
    FF_TEXT 4,45,rankHeadPos,C_CYAN
    FF_TEXT 31,45,rankHeadName,C_CYAN
    FF_TEXT 164,45,rankHeadTime,C_CYAN
    FF_TEXT 208,45,rankHeadScore,C_CYAN
    FF_TEXT 252,45,rankHeadRating,C_CYAN
    FF_TEXT 286,45,rankHeadRank,C_CYAN
    call boardOffset
    mov di,bx
    mov bp,0
dlb_row:
    cmp bp,5
    jae dlb_low
    mov ax,bp
    mov bx,18
    mul bx
    add ax,60
    mov rowY,ax
    mov ax,bp
    mov bh,al
    add bh,'1'
    mov ax,4
    mov dx,rowY
    mov bl,C_YELLOW
    call gfxGlyph
    cmp leaderRows[di+17],0
    jne dlb_filled
    mov ax,31
    mov dx,rowY
    mov si,OFFSET rankEmpty
    mov bl,C_GRAY
    call gfxText
    jmp dlb_next
dlb_filled:
    lea si,leaderRows[di]
    mov ax,31
    mov dx,rowY
    mov bl,C_WHITE
    call gfxText
    mov ax,WORD PTR leaderRows[di+20]
    call formatTime
    mov ax,164
    mov dx,rowY
    mov si,OFFSET timerText
    mov bl,C_CYAN
    call gfxText
    mov ax,WORD PTR leaderRows[di+18]
    mov cx,208
    mov dx,rowY
    mov bl,C_YELLOW
    call drawValue
    xor ax,ax
    mov al,leaderRows[di+17]
    call formatWord
    mov ax,252
    mov dx,rowY
    mov si,OFFSET numberBuf+2
    mov bl,C_GREEN
    call gfxText
    mov bh,leaderRows[di+23]
    mov ax,286
    mov dx,rowY
    mov bl,C_YELLOW
    call gfxGlyph
dlb_next:
    add di,RANK_SIZE
    inc bp
    jmp dlb_row
dlb_low:
    FF_TEXT 14,160,rankLow,C_GRAY
    call boardIndex
    mov bx,ax
    shl bx,1
    mov ax,leaderLow[bx]
    mov cx,160
    mov dx,160
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 205,160,rankHigh,C_GRAY
    call categoryBest
    mov cx,245
    mov dx,160
    mov bl,C_YELLOW
    call drawValue
    cmp scoreBack,STATE_MENU
    jne dlb_result
    FF_TEXT 14,177,rankBack,C_CYAN
    ret
dlb_result:
    FF_TEXT 14,177,rankBackResult,C_CYAN
    ret
drawLeaderboard ENDP

; Draw result statistics once match ends. No simulation changes here.
drawResults PROC NEAR
    call screenBase
    cmp state,STATE_WIN
    jne dres_loss
    FF_RECT 7,10,306,2,C_GREEN
    FF_TEXT 91,16,resultWin,C_GREEN
    jmp dres_header
dres_loss:
    FF_RECT 7,10,306,2,C_RED
    FF_TEXT 82,16,resultLoss,C_RED
dres_header:
    FF_RECT 15,32,96,88,18
    FF_RECT 17,34,92,84,C_NAVY
    FF_TEXT 44,38,resultRank,C_YELLOW
    mov ax,23
    mov dx,57
    mov si,OFFSET ArtServer
    call drawBossSprite
    mov al,rankLetter
    mov rankGlyphText,al
    mov ax,57
    mov dx,52
    mov si,OFFSET rankGlyphText
    mov bl,C_YELLOW
    call drawLarge
    ; Original stepped medal and shield art.
    FF_RECT 42,50,3,18,C_YELLOW
    FF_RECT 80,50,3,18,C_YELLOW
    FF_RECT 45,68,35,2,C_YELLOW
    FF_RECT 50,70,25,2,C_YELLOW
    FF_RECT 55,72,15,2,C_YELLOW
    FF_TEXT 23,84,resultPosition,C_CYAN
    xor ax,ax
    mov al,leaderPosition
    or al,al
    jz dres_no_pos
    mov bh,al
    add bh,'0'
    mov ax,57
    mov dx,96
    mov bl,C_YELLOW
    call gfxGlyph
    jmp dres_stats
dres_no_pos:
    FF_TEXT 23,96,resultNoPos,C_GRAY
dres_stats:
    mov si,OFFSET rankF
    cmp rankLetter,'F'
    je dres_rank_name
    mov si,OFFSET rankS
    cmp rankLetter,'S'
    je dres_rank_name
    xor bx,bx
    mov bl,'D'
    sub bl,rankLetter
    shl bx,1
    mov si,rankNames[bx]
dres_rank_name:
    mov ax,21
    mov dx,108
    mov bl,C_YELLOW
    call gfxText
    FF_TEXT 125,30,finalScore,C_CYAN
    mov ax,score
    mov cx,245
    mov dx,30
    mov bl,C_YELLOW
    call drawValue
    FF_TEXT 125,42,resultRating,C_CYAN
    xor ax,ax
    mov al,rating
    mov cx,245
    mov dx,42
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 125,54,resultTime,C_CYAN
    mov ax,elapsedSeconds
    call formatTime
    FF_TEXT 245,54,timerText,C_WHITE
    FF_TEXT 125,66,resultCombat,C_CYAN
    mov ax,combatSeconds
    call formatTime
    FF_TEXT 245,66,timerText,C_WHITE
    FF_TEXT 125,78,hudHP,C_CYAN
    mov ax,serverHP
    mov cx,245
    mov dx,78
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 125,90,resultWaves,C_CYAN
    xor ax,ax
    mov al,wavesCleared
    mov cx,245
    mov dx,90
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 125,102,resultKills,C_CYAN
    mov ax,totalKills
    mov cx,245
    mov dx,102
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 15,123,resultEarn,C_GREEN
    mov ax,creditsEarned
    mov cx,80
    mov dx,123
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 165,123,resultSpent,C_GREEN
    mov ax,creditsSpent
    mov cx,265
    mov dx,123
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 15,135,resultDeploy,C_CYAN
    mov ax,deployedCount
    mov cx,80
    mov dx,135
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 165,135,resultUpgrade,C_CYAN
    mov ax,upgradeCount
    mov cx,265
    mov dx,135
    mov bl,C_WHITE
    call drawValue
    FF_TEXT 15,147,resultCombo,C_CYAN
    mov ax,bestCombo
    mov cx,80
    mov dx,147
    mov bl,C_WHITE
    call drawValue
    cmp resultBest,1
    jne dres_oldbest
    FF_TEXT 165,147,resultBestText,C_YELLOW
    jmp dres_types
dres_oldbest:
    FF_TEXT 165,147,resultPB,C_GRAY
    call categoryBest
    mov cx,245
    mov dx,147
    mov bl,C_WHITE
    call drawValue
dres_types:
    xor di,di
dres_type_loop:
    cmp di,5
    jae dres_finish
    mov bx,di
    shl bx,1
    mov si,resultTypeLabels[bx]
    mov ax,di
    mov cx,60
    mul cx
    add ax,10
    mov dx,159
    mov bl,C_GRAY
    call gfxText
    mov ax,di
    mov cx,60
    mul cx
    mov cx,ax
    add cx,10
    mov bx,di
    shl bx,1
    mov ax,killCounts[bx]
    mov dx,169
    mov bl,C_WHITE
    call drawValue
    inc di
    jmp dres_type_loop
dres_finish:
    FF_TEXT 15,183,resultKeys,C_YELLOW
    ret
drawResults ENDP

; Large visual boss (24x24), bounded drawing, center on path cell.
drawBossSprite PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    sub ax,6
    jnc dbs_x
    xor ax,ax
dbs_x:
    sub dx,6
    jnc dbs_y
    xor dx,dx
dbs_y:
    mov bp,12
dbs_row:
    mov di,12
dbs_col:
    mov bl,[si]
    or bl,bl
    jz dbs_skip
    mov cx,2
    push si
    mov si,2
    call gfxFillRect
    pop si
dbs_skip:
    inc si
    add ax,2
    dec di
    jnz dbs_col
    sub ax,24
    add dx,2
    dec bp
    jnz dbs_row
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
drawBossSprite ENDP

drawCampaignHUD PROC NEAR
    mov ax,elapsedSeconds
    call formatTime
    FF_TEXT 289,4,timerText,C_GRAY
    ; Locked slots are explicitly marked and the same gate validates placement.
    call maxDefense
    cmp enhancedMode,1
    jne dch_core
    cmp al,3
    jae dch_en4
    FF_RECT 129,180,62,10,C_NAVY
    FF_TEXT 145,181,lockText,C_GRAY
    mov al,2
dch_en4:
    cmp al,4
    jae dch_en5
    FF_RECT 193,180,62,10,C_NAVY
    FF_TEXT 209,181,lockText,C_GRAY
    call maxDefense
dch_en5:
    cmp al,5
    jae dch_extra
    FF_RECT 257,180,62,10,C_NAVY
    FF_TEXT 273,181,lockText,C_GRAY
    jmp dch_extra
dch_core:
    cmp al,3
    jae dch_extra
    FF_RECT 214,180,104,10,C_NAVY
    FF_TEXT 248,181,lockText,C_GRAY
dch_extra:
    call drawBossBar
    cmp inspectFlag,1
    jne dch_banner
    call drawInspect
dch_banner:
    cmp testFlag,1
    je dch_done
    cmp bannerTicks,0
    je dch_done
    call drawWaveBanner
dch_done:
    ret
drawCampaignHUD ENDP

drawBossBar PROC NEAR
    xor di,di
dbb_scan:
    cmp di,ENEMY_MAX
    jae dbb_done
    cmp enemyType[di],5
    jne dbb_next
    mov bx,di
    shl bx,1
    cmp enemyHP[bx],0
    je dbb_next
    FF_RECT 85,17,150,14,C_DARKRED
    FF_TEXT 89,20,bossBarText,C_RED
    mov bx,di
    shl bx,1
    mov ax,enemyHP[bx]
    mov cx,enemyMaxHP[bx]
    or cx,cx
    jnz dbb_max
    mov cx,55
dbb_max:
    cmp ax,cx
    jbe dbb_pct
    mov ax,cx
dbb_pct:
    mov bx,100
    mul bx
    div cx
    call formatWord
    mov cx,ax
    mov ax,210
    mov dx,20
    mov si,OFFSET numberBuf+2
    mov bl,C_WHITE
    call gfxText
    mov bh,37
    mov ax,228
    mov dx,20
    call gfxGlyph
    mov ax,cx
    mov cx,80
    mul cx
    mov bx,100
    div bx
    mov cx,ax
    mov ax,122
    mov dx,20
    mov si,7
    mov bl,C_RED
    call gfxFillRect
    jmp dbb_done
dbb_next:
    inc di
    jmp dbb_scan
dbb_done:
    ret
drawBossBar ENDP

drawWaveBanner PROC NEAR
    FF_RECT 0,70,320,58,C_NAVY
    FF_RECT 0,70,320,2,C_CYAN
    FF_RECT 0,126,320,2,C_CYAN
    FF_TEXT 130,77,bannerWave,C_CYAN
    mov bh,wave
    add bh,'0'
    mov ax,160
    mov dx,77
    mov bl,C_YELLOW
    call gfxGlyph
    xor bx,bx
    mov bl,wave
    dec bx
    shl bx,1
    mov si,waveNames[bx]
    cmp wave,5
    jne dwb_title
    cmp enhancedMode,1
    jne dwb_title
    mov si,OFFSET bossName
dwb_title:
    mov ax,95
    mov dx,90
    mov bl,C_WHITE
    call gfxText
    xor bx,bx
    mov bl,wave
    dec bx
    shl bx,1
    mov si,waveUnlocks[bx]
    cmp enhancedMode,1
    je dwb_unlock
    cmp wave,3
    jb dwb_unlock
    mov si,OFFSET unlockCore
    cmp wave,4
    jne dwb_unlock
    mov si,OFFSET unlockCore4
dwb_unlock:
    mov ax,72
    mov dx,104
    mov bl,C_GREEN
    call gfxText
    cmp wave,1
    je dwb_done
    FF_TEXT 100,116,bannerBonus,C_YELLOW
dwb_done:
    ret
drawWaveBanner ENDP

drawInspect PROC NEAR
    call cursorToCell
    xor di,di
din_scan:
    cmp di,DEF_MAX
    jae din_no
    cmp defType[di],0
    je din_next
    cmp defCell[di],al
    je din_show
din_next:
    inc di
    jmp din_scan
din_no:
    FF_RECT 60,65,200,12,C_NAVY
    FF_TEXT 75,67,inspectNone,C_YELLOW
    ret
din_show:
    FF_RECT 70,65,180,78,C_NAVY
    FF_TEXT 100,70,inspectTitle,C_CYAN
    FF_TEXT 78,82,inspectDmg,C_WHITE
    xor bx,bx
    mov bl,defType[di]
    dec bx
    shl bx,1
    mov ax,defDamage[bx]
    cmp defLevel[di],2
    jne din_dmg
    inc ax
din_dmg:
    mov cx,180
    mov dx,82
    mov bl,C_YELLOW
    call drawValue
    FF_TEXT 78,94,inspectRange,C_WHITE
    xor bx,bx
    mov bl,defType[di]
    dec bx
    shl bx,1
    mov ax,defRange[bx]
    cmp defLevel[di],2
    jne din_range
    add ax,4
din_range:
    mov cx,180
    mov dx,94
    mov bl,C_YELLOW
    call drawValue
    FF_TEXT 78,106,inspectLevel,C_WHITE
    xor ax,ax
    mov al,defLevel[di]
    mov cx,180
    mov dx,106
    mov bl,C_YELLOW
    call drawValue
    FF_TEXT 78,118,inspectKills,C_WHITE
    mov bx,di
    shl bx,1
    mov ax,defKills[bx]
    mov cx,180
    mov dx,118
    mov bl,C_YELLOW
    call drawValue
    FF_TEXT 78,132,inspectClose,C_CYAN
    ret
drawInspect ENDP
