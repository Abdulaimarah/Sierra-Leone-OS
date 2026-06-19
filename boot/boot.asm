; =============================================================================
; SLeOS — Sierra Leone OS Bootloader
; Multiboot 1 Compliant Bootloader Specification
; =============================================================================

MULTIBOOT_PAGE_ALIGN equ 1 << 0           
MULTIBOOT_MEMORY_INFO equ 1 << 1          
MULTIBOOT_MAGIC       equ 0x1BADB002      
MULTIBOOT_FLAGS       equ MULTIBOOT_PAGE_ALIGN | MULTIBOOT_MEMORY_INFO
MULTIBOOT_CHECKSUM    equ -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

section .multiboot
align 4
    dd MULTIBOOT_MAGIC
    dd MULTIBOOT_FLAGS
    dd MULTIBOOT_CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384 ; Allocate a 16 KB stack
stack_top:

section .text
global _start
extern kernel_main ; Declared in kernel.c

_start:
    ; Set up the stack pointer register
    mov esp, stack_top

    ; Push Multiboot parameters
    push ebx
    push eax

    ; Jump to the C kernel
    call kernel_main

.halt_loop:
    cli        
    hlt        
    jmp .halt_loop
