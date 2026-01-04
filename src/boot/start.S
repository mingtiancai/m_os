.section .text
.global _start

_start:
    // 1. 设置栈
    ldr x0, =_stack_top
    mov sp, x0

    // 2. 跳转到 C 语言内核
    bl kernel_main

hang:
    wfe
    b hang
