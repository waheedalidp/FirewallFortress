; VGA drawing routines. Inputs use AX=x, DX=y, BL=color.
; All preserve caller general registers and ES; flags are unspecified.
; DS must address program data. All rendering leaves DF clear.
gfxMode PROC NEAR
    push ax
    mov ax,0013h
    int 10h
    pop ax
    ret
gfxMode ENDP

gfxPaletteLoad PROC NEAR
    push ax
    push cx
    push dx
    push si
    mov dx,03C8h
    xor al,al
    out dx,al
    inc dx
    mov si,OFFSET gfxPalette
    mov cx,66
    cld
gp_loop:
    lodsb
    out dx,al
    loop gp_loop
    pop si
    pop dx
    pop cx
    pop ax
    ret
gfxPaletteLoad ENDP

; BL = fill index. Writes exactly 64000 bytes.
gfxClear PROC NEAR
    push ax
    push cx
    push di
    push es
    mov ax,SEG frameBuffer
    mov es,ax
    xor di,di
    mov al,bl
    mov ah,al
    mov cx,32000
    cld
    rep stosw
    pop es
    pop di
    pop cx
    pop ax
    ret
gfxClear ENDP

gfxPutPixel PROC NEAR
    push ax
    push cx
    push dx
    push di
    push es
    cmp ax,SCREEN_W
    jae px_done
    cmp dx,SCREEN_H
    jae px_done
    mov di,ax
    mov ax,dx
    mov cx,SCREEN_W
    mul cx
    add di,ax
    mov ax,SEG frameBuffer
    mov es,ax
    mov es:[di],bl
px_done:
    pop es
    pop di
    pop dx
    pop cx
    pop ax
    ret
gfxPutPixel ENDP

; AX=x DX=y CX=width SI=height BL=color.
; Clip right/bottom; reject invalid origin and zero dimensions.
gfxFillRect PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push es
    cmp ax,SCREEN_W
    jae rect_done
    cmp dx,SCREEN_H
    jae rect_done
    or cx,cx
    jz rect_done
    or si,si
    jz rect_done
    mov di,ax
    mov bp,SCREEN_W
    sub bp,di
    cmp cx,bp
    jbe rect_w_ok
    mov cx,bp
rect_w_ok:
    mov bp,SCREEN_H
    sub bp,dx
    cmp si,bp
    jbe rect_h_ok
    mov si,bp
rect_h_ok:
    mov ax,dx
    mov bp,SCREEN_W
    mul bp
    add di,ax
    mov bp,SCREEN_W
    sub bp,cx
    mov dx,cx
    mov ax,SEG frameBuffer
    mov es,ax
    mov al,bl
    cld
rect_row:
    mov cx,dx
    rep stosb
    add di,bp
    dec si
    jnz rect_row
rect_done:
    pop es
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
gfxFillRect ENDP

; AX=x DX=y DS:SI=8x8 palette bitmap. 0 means transparent.
gfxSprite8 PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    push bp
    cmp ax,SCREEN_W
    jae spr_done
    cmp dx,SCREEN_H
    jae spr_done
    mov bp,8
spr_row:
    mov cx,8
spr_col:
    mov bl,[si]
    or bl,bl
    jz spr_skip
    call gfxPutPixel
spr_skip:
    inc si
    inc ax
    loop spr_col
    sub ax,8
    inc dx
    dec bp
    jnz spr_row
spr_done:
    pop bp
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
gfxSprite8 ENDP

; AX=x DX=y BH=ASCII uppercase/digit/punctuation BL=color.
; Unknown characters map to a blank. Five bits per row.
gfxGlyph PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push di
    push bp
    xor cx,cx
    mov cl,bh
    cmp cl,'A'
    jb glyph_digit
    cmp cl,'Z'
    ja glyph_blank
    sub cl,'A'
    jmp glyph_index
glyph_digit:
    cmp cl,'0'
    jb glyph_punct
    cmp cl,'9'
    ja glyph_punct
    sub cl,'0'
    add cl,26
    jmp glyph_index
glyph_punct:
    cmp cl,':'
    jne glyph_slash
    mov cl,37
    jmp glyph_index
glyph_slash:
    cmp cl,'/'
    jne glyph_dash
    mov cl,38
    jmp glyph_index
glyph_dash:
    cmp cl,'-'
    jne glyph_plus
    mov cl,39
    jmp glyph_index
glyph_plus:
    cmp cl,'+'
    jne glyph_percent
    mov cl,40
    jmp glyph_index
glyph_percent:
    cmp cl,37
    jne glyph_blank
    mov cl,41
    jmp glyph_index
glyph_blank:
    mov cl,36
glyph_index:
    mov di,cx
    shl di,1
    shl di,1
    shl di,1
    sub di,cx
    add di,OFFSET gfxFont
    mov bp,7
glyph_row:
    mov bh,[di]
    mov cx,5
glyph_col:
    test bh,10h
    jz glyph_skip
    call gfxPutPixel
glyph_skip:
    shl bh,1
    inc ax
    loop glyph_col
    sub ax,5
    inc dx
    inc di
    dec bp
    jnz glyph_row
    pop bp
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    ret
gfxGlyph ENDP

; AX=x DX=y DS:SI=zero-terminated ASCII string BL=color.
gfxText PROC NEAR
    push ax
    push bx
    push dx
    push si
txt_next:
    cmp ax,SCREEN_W
    jae txt_done
    cmp dx,SCREEN_H
    jae txt_done
    mov bh,[si]
    or bh,bh
    jz txt_done
    call gfxGlyph
    add ax,6
    inc si
    jmp txt_next
txt_done:
    pop si
    pop dx
    pop bx
    pop ax
    ret
gfxText ENDP

; Publish completed frame only. Render never clears the front VGA buffer.
; Retrace polling is bounded so unsupported/stuck status cannot hang DOS.
gfxPresent PROC NEAR
    push ax
    push cx
    push dx
    push si
    push di
    push ds
    push es
    cmp testFlag,1
    je gp_copy
    mov dx,03DAh
    mov cx,2048
gp_wait_old:
    in al,dx
    test al,8
    jz gp_wait_new_begin
    loop gp_wait_old
    jmp gp_copy
gp_wait_new_begin:
    mov cx,2048
gp_wait_new:
    in al,dx
    test al,8
    jnz gp_copy
    loop gp_wait_new
gp_copy:
    xor dx,dx
    cmp testFlag,1
    je gp_copy_select
    cmp state,STATE_PLAY
    jne gp_copy_select
    cmp shakeEnabled,1
    jne gp_copy_select
    cmp bannerTicks,14
    jb gp_copy_select
    mov dl,bannerTicks
    and dl,1
    inc dl
gp_copy_select:
    mov ax,SEG frameBuffer
    mov ds,ax
    mov ax,0A000h
    mov es,ax
    xor si,si
    xor di,di
    cld
    or dl,dl
    jnz gp_shift
    mov cx,32000
    rep movsw
    jmp gp_end
gp_shift:
    mov dh,200
gp_shift_row:
    cmp dl,1
    jne gp_shift_left
    xor al,al
    stosb
    mov cx,319
    rep movsb
    inc si
    jmp gp_shift_next
gp_shift_left:
    inc si
    mov cx,319
    rep movsb
    xor al,al
    stosb
gp_shift_next:
    dec dh
    jnz gp_shift_row
gp_end:
    pop es
    pop ds
    pop di
    pop si
    pop dx
    pop cx
    pop ax
    ret
gfxPresent ENDP
