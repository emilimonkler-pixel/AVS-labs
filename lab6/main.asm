section .data
    a db 1
    b db 5
    h db 1
    message db "Result: ", 0
    newline db 10, 0

section .bss
    sum resd 1
    buf resb 12

section .text
    global _start

_start:
    movsx eax, byte [a]
    movsx ebx, byte [b]
    movsx ecx, byte [h]
    xor edx, edx

loop_start:
    cmp eax, ebx
    jg end_loop

    imul esi, eax, 3
    sub esi, 6
    add edx, esi

    add eax, ecx
    jmp loop_start

end_loop:
    mov [sum], edx

    mov edx, 8
    mov ecx, message
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov eax, [sum]
    call print_number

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
