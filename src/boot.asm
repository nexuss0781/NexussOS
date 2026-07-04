global start
extern kernel_main

section .text
bits 32
start:
    ; Set up stack
    mov esp, stack_top

    ; Pass multiboot info pointer to kernel_main
    push ebx
    push eax

    ; Call the kernel
    call kernel_main

    ; Halt if kernel returns
    cli
.hang:
    hlt
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384 ; 16 KB stack
stack_top:
