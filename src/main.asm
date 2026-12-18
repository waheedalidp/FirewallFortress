; Firewall Fortress - Phase 03 VGA graphics engine.
; COAL Lab CS 226L. Group names/roll numbers to be supplied.
.8086
.MODEL SMALL
.STACK 200h
INCLUDE include/constants.inc
INCLUDE include/graphics_macros.inc
.DATA
    testFlag DB 0
    passMsg DB 'FF_SMOKE_OK',13,10,'FF_GFX_OK',13,10,'$'
    failMsg DB 'FF_SMOKE_FAIL',13,10,'$'
    frameName DB 'FRAME.RAW',0
    demoScore DB 'SCORE 000450',0
    demoHP DB 'HP',0
    demoWave DB 'WAVE 3/5',0
    demoCredit DB 'CR 250',0
    demoFW DB '1 FW 50',0
    demoAV DB '2 AV 100',0
    demoIPS DB '3 IPS 150',0
    demoFooter DB 'GRAPHICS DEMO - PRESS ANY KEY',0
    testText DB 'A',0
INCLUDE assets/palette.inc
INCLUDE assets/font.inc
INCLUDE assets/sprites.inc

.CODE
main PROC
    ; At EXE entry ES is PSP. Recognize /TEST, otherwise preview waits.
    mov ax,@data
    mov ds,ax
    xor cx,cx
    mov cl,es:[80h]
    mov si,81h
scan_space:
    jcxz mode_start
    cmp BYTE PTR es:[si],' '
    jne scan_arg
    inc si
    dec cx
    jmp scan_space
scan_arg:
    cmp cx,5
    jb mode_start
    cmp BYTE PTR es:[si],'/'
    jne mode_start
    cmp BYTE PTR es:[si+1],'T'
    jne mode_start
    cmp BYTE PTR es:[si+2],'E'
    jne mode_start
    cmp BYTE PTR es:[si+3],'S'
    jne mode_start
    cmp BYTE PTR es:[si+4],'T'
    jne mode_start
    mov testFlag,1
mode_start:
    call gfxMode
    mov ah,0Fh
    int 10h
    cmp al,13h
    jne failed
    call gfxPaletteLoad
    call testGraphics
    jc failed
    call drawDemo
    cmp testFlag,1
    jne wait_key
    call saveFrame
    jc failed
    jmp success_exit
wait_key:
    xor ah,ah
    int 16h
success_exit:
    mov ax,0003h
    int 10h
    mov ah,0Fh
    int 10h
    cmp al,03h
    jne failed
    mov dx,OFFSET passMsg
    mov ah,09h
    int 21h
    mov ax,4C00h
    int 21h
failed:
    mov ax,0003h
    int 10h
    mov dx,OFFSET failMsg
    mov ah,09h
    int 21h
    mov ax,4C01h
    int 21h
main ENDP

; /TEST only: export exact live frame buffer through DOS file services.
; CF signals any failed create, write or close.
saveFrame PROC NEAR
    mov dx,OFFSET frameName
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc save_error
    mov bx,ax
    push ds
    mov ax,0A000h
    mov ds,ax
    xor dx,dx
    mov cx,FRAME_BYTES
    mov ah,40h
    int 21h
    pop ds
    jc save_close_error
    cmp ax,FRAME_BYTES
    jne save_close_error
    mov ah,3Eh
    int 21h
    ret
save_close_error:
    mov ah,3Eh
    int 21h
save_error:
    stc
    ret
saveFrame ENDP
INCLUDE src/graphics.inc
INCLUDE src/graphics_tests.inc
INCLUDE src/graphics_demo.inc
END main
