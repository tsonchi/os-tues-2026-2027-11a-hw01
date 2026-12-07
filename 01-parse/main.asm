default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
    ; Допълнете тук
    mov rbx, 0
next_char:
    movzx rax, byte [rsi]
    cmp rax, 0
    je parse_done
    sub rax, '0'

    mov r8, rbx
    mov rcx, 9
times10:
    add rbx, r8
    dec rcx
    jnz times10

    add rbx, rax
    add rsi, 1
    jmp next_char
parse_done:
    ret

print:
    ; Поставете функцията print от задачата в час
    mov rax, rbx
    mov rdi, buffer
    add rdi, 20
    mov rcx, 10
next_digit:
    mov rdx, 0
    div rcx
    add rdx, '0'
    sub rdi, 1
    mov [rdi], dl
    cmp rax, 0
    jne next_digit

    mov rsi, rdi
    mov rdx, buffer
    add rdx, 20
    sub rdx, rsi
    mov rax, 1
    mov rdi, 1
    syscall
    ret

_start:
    mov rsi, number
    call parse

    ; Добавете 1 към полученото число
    add rbx, 1

    call print

    mov rax, 60
    mov rdi, 0
    syscall