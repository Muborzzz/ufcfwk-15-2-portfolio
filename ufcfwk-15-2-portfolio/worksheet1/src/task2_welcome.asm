%include "asm_io.inc"

segment .data
    ask_name    db "Enter your name: ", 0
    ask_count   db "Enter count (51-99): ", 0
    hello_msg   db "Welcome, ", 0
    err_msg     db "Error: count must be greater than 50 and less than 100.", 10, 0

segment .bss
    name_buf    resb 64

segment .text
    global asm_main
asm_main:
    enter   0, 0
    pusha

    mov     eax, ask_name
    call    print_string

    mov     edi, name_buf
    mov     ecx, 63
.read_name:
    call    read_char
    cmp     eax, 10
    je      .name_done
    cmp     eax, 13
    je      .read_name
    mov     [edi], al
    inc     edi
    loop    .read_name
.name_done:
    mov     byte [edi], 0

    mov     eax, ask_count
    call    print_string
    call    read_int

    cmp     eax, 50
    jle     .invalid
    cmp     eax, 100
    jge     .invalid

    mov     ecx, eax
.print_loop:
    mov     eax, hello_msg
    call    print_string
    mov     eax, name_buf
    call    print_string
    call    print_nl
    loop    .print_loop
    jmp     .done

.invalid:
    mov     eax, err_msg
    call    print_string

.done:
    popa
    mov     eax, 0
    leave
    ret
