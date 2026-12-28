section .data
    val db 11001000b
    message db "Result: ", 0
    newline db 10, 0

section .bss
    res db 1

section .text
    global _start

_start:
    mov al, [val]

    mov bl, al
    and bl, 11001000b
    cmp bl, 11001000b
    je set_true

    mov bl, al
    and bl, 01010110b
    cmp bl, 01010110b
    je set_true

    mov bl, al
    and bl, 11000101b
    cmp bl, 11000101b
    je set_true

    mov byte [res], '0'
    jmp print_res

set_true:
    mov byte [res], '1'

print_res:
    mov edx, 8
    mov ecx, message
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov edx, 1
    mov ecx, res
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
