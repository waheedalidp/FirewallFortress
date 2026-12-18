; Optional PC speaker and persistent per-mode high scores.
; No delay loops: poll BIOS time only while a short cue is playing.
; AX = PIT channel 2 divisor; preserves AX,DX.
speakerStart PROC NEAR
    push ax
    push dx
    cmp soundEnabled,1
    jne ss_done
    push ax
    mov al,0B6h
    out 43h,al
    pop ax
    out 42h,al
    mov al,ah
    out 42h,al
    in al,61h
    or al,3
    out 61h,al
    push cx
    xor ah,ah
    int 1Ah
    mov soundTick,dx
    mov soundActive,1
    pop cx
ss_done:
    pop dx
    pop ax
    ret
speakerStart ENDP

; Clear both speaker-gate bits while preserving all unrelated bits.
speakerStop PROC NEAR
    push ax
    in al,61h
    and al,0FCh
    out 61h,al
    mov soundActive,0
    pop ax
    ret
speakerStop ENDP

soundService PROC NEAR
    cmp soundActive,0
    je svc_done
    push ax
    push cx
    push dx
    xor ah,ah
    int 1Ah
    sub dx,soundTick
    cmp dx,2
    jb svc_keep
    call speakerStop
svc_keep:
    pop dx
    pop cx
    pop ax
svc_done:
    ret
soundService ENDP

; Suppress automatic event sounds in accelerated deterministic tests.
soundCue PROC NEAR
    cmp testFlag,1
    je cue_done
    call speakerStart
cue_done:
    ret
soundCue ENDP

; Read exactly six bytes: signature 4646h, core best, enhanced best.
; A seventh-byte read capacity also detects unexpected excess data.
; Missing/truncated/malformed files are harmless and start at zero.
loadBest PROC NEAR
    push ax
    push bx
    push cx
    push dx
    push si
    mov bestCore,0
    mov bestEnhanced,0
    mov dx,scorePath
    mov ax,3D00h
    int 21h
    jc lb_done
    mov bx,ax
    mov dx,OFFSET scoreBuffer
    mov cx,7
    mov ah,3Fh
    int 21h
    jc lb_close
    cmp ax,6
    jne lb_close
    cmp WORD PTR scoreBuffer,4646h
    jne lb_close
    mov ax,WORD PTR scoreBuffer+2
    mov bestCore,ax
    mov ax,WORD PTR scoreBuffer+4
    mov bestEnhanced,ax
lb_close:
    mov ah,3Eh
    int 21h
lb_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
loadBest ENDP

; Save in the current directory. Failure is nonfatal; in-memory best
; remains available. Save only when a completed run improves its best.
saveBest PROC NEAR
    push ax
    push bx
    push cx
    push dx
    mov WORD PTR scoreBuffer,4646h
    mov ax,bestCore
    mov WORD PTR scoreBuffer+2,ax
    mov ax,bestEnhanced
    mov WORD PTR scoreBuffer+4,ax
    mov dx,scorePath
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc sb_fail
    mov bx,ax
    mov dx,OFFSET scoreBuffer
    mov cx,6
    mov ah,40h
    int 21h
    jc sb_close_fail
    cmp ax,6
    jne sb_close_fail
    mov ah,3Eh
    int 21h
    jmp sb_done
sb_close_fail:
    mov ah,3Eh
    int 21h
sb_fail:
    stc
sb_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
saveBest ENDP

updateBest PROC NEAR
    push ax
    mov ax,score
    cmp enhancedMode,1
    je ub_enhanced
    cmp ax,bestCore
    jbe ub_done
    mov bestCore,ax
    jmp ub_save
ub_enhanced:
    cmp ax,bestEnhanced
    jbe ub_done
    mov bestEnhanced,ax
ub_save:
    call saveBest
ub_done:
    pop ax
    ret
updateBest ENDP

recordBest PROC NEAR
    cmp difficulty,0
    jne rb_done
    cmp testFlag,1
    je rb_done
    call updateBest
rb_done:
    ret
recordBest ENDP

; AX = best score for the selected mode.
currentBest PROC NEAR
    mov ax,bestCore
    cmp enhancedMode,1
    jne cb_done
    mov ax,bestEnhanced
cb_done:
    ret
currentBest ENDP
