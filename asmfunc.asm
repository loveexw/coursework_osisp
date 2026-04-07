global get_pid_from_asm

section .text
get_pid_from_asm:
    mov rax, 39
    syscall
    ret
