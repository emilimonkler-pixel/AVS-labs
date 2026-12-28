section .data
    A dw 10
    B dw 4
    C dw 3
    X dw 0

section .text
    global _start

_start:
    mov ax, [A]
    sub ax, [B]
    imul ax, 5

    mov bx, [C]
    shl bx, 1
    sub ax, bx

    add ax, 5
    mov [X], ax

    mov eax, 60
    xor edi, edi
    syscall
