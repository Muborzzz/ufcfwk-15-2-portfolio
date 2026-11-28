%include "asm_io.inc"

segment .data
    out_msg db "Sum of 1..100: ", 0

segment .bss
    arr     resd 100

segment .text
    global asm_main
asm_main:
    enter   0, 0
    pusha

    xor     ecx, ecx
.init_loop:
    mov     eax, ecx
    inc     eax
    mov     [arr + ecx * 4], eax
    inc     ecx
    cmp     ecx, 100
    jl      .init_loop

    xor     eax, eax
    xor     ecx, ecx
.sum_loop:
    add     eax, [arr + ecx * 4]
    inc     ecx
    cmp     ecx, 100
    jl      .sum_loop

    mov     ebx, eax
    mov     eax, out_msg
    call    print_string
    mov     eax, ebx
    call    print_int
    call    print_nl

    popa
    mov     eax, 0
    leave
    ret
