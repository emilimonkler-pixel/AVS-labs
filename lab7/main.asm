section .data
    MASS dw 10, 24, 76, 479, -347, 281, -24, 70, 124, 97
    message db "Result: ", 0
    space db " ", 0
    newline db 10, 0

section .bss
    buf resb 12

section .text
    global _start

_start:
    mov ebx, MASS
    mov ecx, 5

swap_loop:
    mov ax, [ebx]
    mov dx, [ebx + 2]
    mov [ebx], dx
    mov [ebx + 2], ax
    add ebx, 4
    loop swap_loop

    mov edx, 8
    mov ecx, message
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov ebx, MASS
    mov ecx, 10

print_array:
    push ecx
    push ebx

    movsx eax, word [ebx]
    call print_number

    mov edx, 1
    mov ecx, space
    mov ebx, 1
    mov eax, 4
    int 0x80

    pop ebx
    pop ecx
    add ebx, 2
    loop print_array

    mov edx, 1
    mov ecx, newline
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov eax, 1
    xor ebx, ebx
    int 0x80

print_number:
    push eax
    push ebx
    push ecx
    push edx
    push edi

    mov edi, buf + 11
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
    jne print_buf
    dec edi
    mov byte [edi], '-'

print_buf:
    mov ecx, edi
    mov edx, buf + 11
    sub edx, edi
    mov ebx, 1
    mov eax, 4
    int 0x80

    pop edi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret
