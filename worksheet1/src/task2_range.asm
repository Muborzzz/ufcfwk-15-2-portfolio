%include "asm_io.inc"

segment .data
    ask_start   db "Enter start (1-100): ", 0
    ask_end     db "Enter end (1-100): ", 0
    out_msg     db "Range sum: ", 0
    err_msg     db "Error: invalid range.", 10, 0

segment .bss
    arr         resd 100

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

    mov     eax, ask_start
    call    print_string
    call    read_int
    mov     ebx, eax

    mov     eax, ask_end
    call    print_string
    call    read_int
    mov     edx, eax

    cmp     ebx, 1
    jl      .invalid
    cmp     edx, 100
    jg      .invalid
    cmp     ebx, edx
    jg      .invalid

    xor     eax, eax
    mov     ecx, ebx
    dec     ecx
.sum_loop:
    add     eax, [arr + ecx * 4]
    inc     ecx
    cmp     ecx, edx
    jl      .sum_loop

    mov     ebx, eax
    mov     eax, out_msg
    call    print_string
    mov     eax, ebx
    call    print_int
    call    print_nl
    jmp     .done

.invalid:
    mov     eax, err_msg
    call    print_string

.done:
    popa
    mov     eax, 0
    leave
    ret
