; Fixed 16-byte records; six independent five-entry boards.
; name[9], rating, score word, time word, HP, rank. Rating zero = empty.
boardIndex PROC NEAR
    xor ax,ax
    mov al,enhancedMode
    mov bl,3
    mul bl
    add al,difficulty
    ret
boardIndex ENDP

; BX = byte offset of first record, AX = category index.
boardOffset PROC NEAR
    call boardIndex
    push ax
    mov bx,80
    mul bx
    mov bx,ax
    pop ax
    ret
boardOffset ENDP

clearLeaderboard PROC NEAR
    push ax
    push cx
    push di
    push es
    mov ax,ds
    mov es,ax
    mov di,OFFSET leaderRows
    xor al,al
    mov cx,OFFSET leaderEnd-OFFSET leaderRows
    cld
    rep stosb
    pop es
    pop di
    pop cx
    pop ax
    ret
clearLeaderboard ENDP

loadLeaderboard PROC NEAR
    call clearLeaderboard
    mov dx,leaderPath
    mov ax,3D00h
    int 21h
    jc ll_done
    mov bx,ax
    mov dx,OFFSET leaderSignature
    mov cx,OFFSET leaderEnd-OFFSET leaderSignature+1
    mov ah,3Fh
    int 21h
    jc ll_invalid_close
    cmp ax,OFFSET leaderEnd-OFFSET leaderSignature
    jne ll_invalid_close
    mov ah,3Eh
    int 21h
    cmp leaderSignature,5234h
    jne ll_invalid
    xor si,si
ll_validate:
    cmp si,RANK_COUNT*RANK_SIZE
    jae ll_done
    cmp leaderRows[si+9],0
    je ll_next
    cmp leaderRows[si+9],100
    ja ll_invalid
    cmp BYTE PTR leaderRows[si+8],0
    jne ll_invalid
    cmp WORD PTR leaderRows[si+12],5999
    ja ll_invalid
    cmp leaderRows[si+14],100
    ja ll_invalid
    mov al,leaderRows[si+15]
    cmp al,'A'
    jb ll_invalid
    cmp al,'D'
    jbe ll_next
    cmp al,'S'
    jne ll_invalid
ll_next:
    add si,RANK_SIZE
    jmp ll_validate
ll_invalid_close:
    mov ah,3Eh
    int 21h
ll_invalid:
    mov leaderSignature,5234h
    call clearLeaderboard
ll_done:
    ret
loadLeaderboard ENDP

saveLeaderboard PROC NEAR
    mov leaderSignature,5234h
    mov dx,leaderPath
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc sl_fail
    mov bx,ax
    mov dx,OFFSET leaderSignature
    mov cx,OFFSET leaderEnd-OFFSET leaderSignature
    mov ah,40h
    int 21h
    jc sl_close_fail
    cmp ax,OFFSET leaderEnd-OFFSET leaderSignature
    jne sl_close_fail
    mov ah,3Eh
    int 21h
    ret
sl_close_fail:
    mov ah,3Eh
    int 21h
sl_fail:
    stc
    ret
saveLeaderboard ENDP

; Highest recorded score in current category (even if rank is not first).
categoryBest PROC NEAR
    push bx
    push cx
    push si
    call boardOffset
    mov si,bx
    xor ax,ax
    mov cx,5
cbest_loop:
    cmp leaderRows[si+9],0
    je cbest_next
    cmp ax,WORD PTR leaderRows[si+10]
    jae cbest_next
    mov ax,WORD PTR leaderRows[si+10]
cbest_next:
    add si,RANK_SIZE
    loop cbest_loop
    pop si
    pop cx
    pop bx
    ret
categoryBest ENDP

; Compare current result with SI record, CF=1 if strictly better.
betterRecord PROC NEAR
    mov al,rating
    cmp al,leaderRows[si+9]
    ja br_yes
    jb br_no
    mov ax,score
    cmp ax,WORD PTR leaderRows[si+10]
    ja br_yes
    jb br_no
    mov ax,elapsedSeconds
    cmp ax,WORD PTR leaderRows[si+12]
    jb br_yes
    ja br_no
    mov al,BYTE PTR serverHP
    cmp al,leaderRows[si+14]
    ja br_yes
br_no:
    clc
    ret
br_yes:
    stc
    ret
betterRecord ENDP

; Insert once, preserving order, record position, and lowest victory score.
insertResult PROC NEAR
    push es
    call boardOffset
    mov di,ax
    shl di,1
    mov ax,score
    cmp leaderLow[di],0
    je ir_low
    cmp ax,leaderLow[di]
    jae ir_scan_begin
ir_low:
    mov leaderLow[di],ax
ir_scan_begin:
    mov si,bx
    mov cx,5
    mov leaderPosition,1
ir_scan:
    cmp leaderRows[si+9],0
    je ir_insert
    call betterRecord
    jc ir_insert
    add si,RANK_SIZE
    inc leaderPosition
    loop ir_scan
    mov leaderPosition,0
    jmp ir_done
ir_insert:
    ; Move tail backwards; SI is insertion offset, CX entries remaining.
    push si
    push cx
    mov ax,ds
    mov es,ax
    mov di,bx
    add di,OFFSET leaderRows+79
    mov si,di
    sub si,RANK_SIZE
    dec cx
    shl cx,1
    shl cx,1
    shl cx,1
    shl cx,1
    std
    rep movsb
    cld
    pop cx
    pop di
    add di,OFFSET leaderRows
    mov si,OFFSET playerName
    mov cx,9
    rep movsb
    mov al,rating
    stosb
    mov ax,score
    stosw
    mov ax,elapsedSeconds
    stosw
    mov al,BYTE PTR serverHP
    stosb
    mov al,rankLetter
    stosb
ir_done:
    pop es
    ret
insertResult ENDP

finishMatch PROC NEAR
    call computeRating
    mov leaderPosition,0
    mov resultBest,0
    cmp state,STATE_WIN
    jne fm_done
    call categoryBest
    cmp score,ax
    jbe fm_insert
    mov resultBest,1
fm_insert:
    call insertResult
    cmp testFlag,1
    je fm_done
    call saveLeaderboard
    call recordBest
fm_done:
    ret
finishMatch ENDP
