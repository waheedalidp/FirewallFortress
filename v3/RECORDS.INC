; Disk record layout: name[17], rating, score, seconds, HP, grade, waves.
category proc near
 xor ax,ax
 mov al,survival
 shl ax,1
 shl ax,1
 add al,mapId
 shl ax,1
 add al,enhanced
 mov bl,3
 mul bl
 add al,difficulty
 mov di,ax
 shl di,1
 mov bx,130
 mul bx
 mov boardBase,ax
 ret
category endp
saveData proc near
 mov saveError,1
 mov dx,savePath
 xor cx,cx
 mov ah,3ch
 int 21h
 jc svExit
 mov bx,ax
 mov dx,offset signature
 mov cx,offset saveEnd-offset signature
 mov ah,40h
 int 21h
 jc svClose
 cmp ax,cx
 jne svClose
 mov saveError,0
svClose:
 mov ah,3eh
 int 21h
 jnc svExit
 mov saveError,1
svExit:
 ret
saveData endp
loadData proc near
 mov dx,savePath
 mov ax,3d00h
 int 21h
 jc ldEnd
 mov bx,ax
 mov dx,offset signature
 mov cx,offset saveEnd-offset signature+1
 mov ah,3fh
 int 21h
 pushf
 push ax
 mov ah,3eh
 int 21h
 pop ax
 popf
 jc ldInvalid
 cmp ax,offset saveEnd-offset signature
 jne ldInvalid
 cmp signature,3346h
 jne ldInvalid
 cmp unlocked,3
 ja ldInvalid
 xor bx,bx
ldNext:
 cmp records[bx+16],0
 jne ldInvalid
 cmp records[bx+17],100
 ja ldInvalid
 cmp word ptr records[bx+20],5999
 ja ldInvalid
 cmp records[bx+22],100
 ja ldInvalid
 add bx,26
 cmp bx,6240
 jb ldNext
 ret
ldInvalid:
 mov signature,3346h
 push ds
 pop es
 mov di,offset unlocked
 xor al,al
 mov cx,offset saveEnd-offset unlocked
 rep stosb
 mov saveError,1
ldEnd:
 ret
loadData endp
unlockBadge proc near
 cmp awards[bx],1
 je ubDone
 mov awards[bx],1
 inc bl
 mov achievement,bl
 mov notice,18
ubDone:
 ret
unlockBadge endp
earnAwards proc near
 cmp lifetime,100
 jb eaPerfect
 mov bx,3
 call unlockBadge
eaPerfect:
 cmp perfect,3
 jb eaBoss
 mov bx,4
 call unlockBadge
eaBoss:
 cmp killTable[8],0
 je eaSurv
 mov bx,5
 call unlockBadge
eaSurv:
 cmp survival,1
 jne eaEnd
 cmp wavesWon,10
 jb eaEnd
 mov bx,7
 call unlockBadge
eaEnd:
 ret
earnAwards endp
finishRun proc near
 call silence
 call earnAwards
 mov placeNum,0
 mov isBest,0
 call computeRating
 cmp survival,1
 je frRecord
 cmp playState,3
 jne frSave
 cmp mapId,3
 jne frMap
 mov campaignClear,1
frMap:
 mov al,mapId
 cmp al,unlocked
 jne frBadges
 cmp al,3
 jae frBadges
 inc unlocked
frBadges:
 cmp hp,100
 jne frFast
 xor bx,bx
 call unlockBadge
frFast:
 cmp elapsed,240
 ja frHard
 mov bx,1
 call unlockBadge
frHard:
 cmp difficulty,2
 jne frFew
 cmp grade,'S'
 jne frFew
 mov bx,2
 call unlockBadge
frFew:
 cmp peak,8
 ja frRecord
 mov bx,6
 call unlockBadge
frRecord:
 call category
 mov ax,score
 cmp ax,highs[di]
 jbe frLow
 mov highs[di],ax
 mov isBest,1
frLow:
 cmp lows[di],0
 je frSetLow
 cmp ax,lows[di]
 jae frScan
frSetLow:
 mov lows[di],ax
frScan:
 mov si,boardBase
 mov placeNum,1
frRow:
 cmp records[si],0
 je frInsert
 cmp survival,0
 je frRating
 mov ax,wavesWon
 cmp ax,word ptr records[si+24]
 ja frInsert
 jb frNext
 jmp frScore
frRating:
 mov al,rating
 cmp al,records[si+17]
 ja frInsert
 jb frNext
frScore:
 mov ax,score
 cmp ax,word ptr records[si+18]
 ja frInsert
 jb frNext
 mov ax,elapsed
 cmp ax,word ptr records[si+20]
 jb frInsert
 ja frNext
 mov al,byte ptr hp
 cmp al,records[si+22]
 ja frInsert
frNext:
 add si,26
 inc placeNum
 cmp placeNum,5
 jbe frRow
 mov placeNum,0
 jmp frSave
frInsert:
 push ds
 pop es
 mov di,boardBase
 add di,104
 mov cx,di
 sub cx,si
 push si
 add di,offset records+25
 mov si,di
 sub si,26
 std
 rep movsb
 cld
 pop di
 add di,offset records
 mov si,offset player
 mov cx,17
 rep movsb
 mov al,rating
 stosb
 mov ax,score
 stosw
 mov ax,elapsed
 stosw
 mov al,byte ptr hp
 stosb
 mov al,grade
 stosb
 mov ax,wavesWon
 stosw
frSave:
 call saveData
 ret
finishRun endp
computeRating PROC NEAR
    push ax
    push bx
    push cx
    push dx
    mov rating,0
    mov grade,'F'
    cmp playState,3
    jne crt_done
    mov bx,18000
    cmp enhanced,1
    jne crt_score
    mov bx,23000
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
    mov bx,elapsed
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
    mov ax,hp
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
    mov grade,al
crt_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
computeRating ENDP
