section .data
    three dq 3.0
    two dq 2.0

section .text
global f1, f1d, f1dd
global f2, f2d, f2dd
global f3, f3d, f3dd

exponent:
    push ebp
    mov ebp, esp
    finit
    
    fld qword[ebp + 8] ; x

    ; e^-x = 2 ^ (-x / ln2) = 2 ^ (-x * log2(e))

    ; get value of -x / ln2
    fchs ; change sign
    fldln2
    fdiv
    
    ; take int and frac part and raise two to this powers
    fld st0
    frndint
    fsub st1, st0

    ; st0 - int, st1 - frac
    
    fxch ; st0 - frac, st1 - int
    f2xm1 ; 2^frac - 1
    fld1
    fadd ; 2^frac
    
    fscale ; st0 * 2 ^ st1
    
    leave
    ret

f1: ; e^-x + 3
    push ebp
    mov ebp, esp
    finit
    
    sub esp, 8
    push dword[ebp + 12]
    push dword[ebp + 8]
    call exponent
    add esp, 16
    
    fld qword[three]
    fadd
    
    leave
    ret
    
f1d: ; f1' = -e^-x
    push ebp
    mov ebp, esp
    finit
    
    sub esp, 8
    push dword[ebp + 12]
    push dword[ebp + 8]
    call f1
    add esp, 16
    
    fld qword[three]
    fsub

    fchs ; Change sign
    
    leave
    ret

f1dd: ; f1'' = e^x
    push ebp
    mov ebp, esp
    finit
    
    sub esp, 8
    push dword[ebp + 12]
    push dword[ebp + 8]
    call f1d
    add esp, 16

    fchs ; Change sign
    
    leave
    ret
    
    
f2: ; 2x - 2
    push ebp
    mov ebp, esp
    finit
    
    fld qword[two]
    fld qword[ebp + 8]
    fmul
    
    fld qword[two]
    fsub
    
    leave
    ret
    
f2d: ; 2
    push ebp
    mov ebp, esp
    
    fld qword[two]
    
    leave
    ret
    
f2dd: ; 0
    push ebp
    mov ebp, esp
    finit
    
    fldz
    
    leave
    ret
    

f3: ; 1 / x
    push ebp
    mov ebp, esp
    finit
    
    fld1
    fld qword[ebp + 8]
    fdiv
    
    leave
    ret

f3d: ; -1 / x ^ 2
    push ebp
    mov ebp, esp
    finit
    
    sub esp, 8
    push dword[ebp + 12]
    push dword[ebp + 8]
    call f3
    add esp, 16
    
    fld st0
    fmul

    fchs
    
    leave
    ret

f3dd: ; 2 / x ^ 3
    push ebp
    mov ebp, esp
    finit
    
    sub esp, 8
    push dword[ebp + 12]
    push dword[ebp + 8]
    call f3d
    add esp, 16
    
    sub esp, 8
    push dword[ebp + 12]
    push dword[ebp + 8]
    call f3
    add esp, 16
    
    fmul
    
    fld qword[two]
    fchs
    fmul
    
    leave
    ret


section .note.GNU-stack