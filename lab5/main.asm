section .data
    A db 1
    B db 2
    C db 3
    D db 5
    X db 16
    result dw 0
    message db "Result: ", 0
    newline db 10, 0
    buf times 8 db 0

section .text
    global _start

_start:
    mov al, [X]
    cmp al, 10
    jl below_ten

    mov al, [A]
    imul byte [X]
    mov bx, ax

    mov al, [B]
    mov cl, 7
    imul cl
    add bx, ax
    mov [result], bx
    jmp print_result

below_ten:
    mov al, [C]
    imul byte [X]
    mov bx, ax

    mov al, [D]
    mov cl, 4
    imul cl
    sub bx, ax
    mov [result], bx

print_result:
    mov edx, 8
    mov ecx, message
    mov ebx, 1
    mov eax, 4
    int 0x80

    movsx eax, word [result]
    mov edi, buf + 7
    mov byte [edi], 0
    xor esi, esi

    cmp eax, 0
    jge convert_loop
    neg eax
    mov esi, 1

convert_loop:
    xor edx, edx
    mov ecx, 10
    div ecx
    add dl, '0'
    dec edi
    mov [edi], dl
    test eax, eax
    jnz convert_loop

    cmp esi, 1
    jne do_print
    dec edi
    mov byte [edi], '-'

do_print:
    mov ecx, edi
    mov edx, buf + 7
    sub edx, edi
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov edx, 1
    mov ecx, newline
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov eax, 1
    xor ebx, ebx
    int 0x80
