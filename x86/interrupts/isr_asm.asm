;------------------ISR---------------------------
;ISR - Interrupt service routine - The piece of code that runs when the interrupt occurs

bits 32

extern ISR_exception_handler  ;from the c file

;macro for CPU exceptions that automatically push an error code
%macro isr_err_stub 1
isr_stub_%+%1:
    push %1 ;push interrupt number
    jmp isr_common
%endmacro

;macro for interrupts/exceptions that DO NOT push an error code
%macro isr_no_err_stub 1
isr_stub_%+%1:
    push 0 ;push dummy error code (0)
    push %1 ;push interrupt number
    jmp isr_common
%endmacro

;common stub that saves CPU state, calls C handler, and restores state
isr_common:
    pusha
    xor eax, eax
    mov ax, ds
    push eax ;save data segment descriptor

    mov ax, 0x10 ;load kernel data segment descriptor
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp ;pass pointer to Registers struct on the stack (Registers* regs)
    call ISR_exception_handler
    add esp, 4 ;clean up the pushed esp argument

    pop eax ;restore orirginal data segment
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    add esp, 8 ;clean up pushed error code (4 bytes) and interrupt number (4 bytes)
    iret

;0-31: CPU Exceptions
isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub    8
isr_no_err_stub 9
isr_err_stub    10
isr_err_stub    11
isr_err_stub    12
isr_err_stub    13
isr_err_stub    14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub    17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_no_err_stub 21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_no_err_stub 29
isr_err_stub    30
isr_no_err_stub 31

;32-47 Hardware Interrupts (IRQs for drivers like Timer, Keyboard, Mouse, etc.)
%assign i 32
%rep 16
    isr_no_err_stub i
%assign i i+1
%endrep

;table of pointers to all 48 stubs for IDT initialization in c
global isr_stub_table
isr_stub_table:
%assign i 0 
%rep    48 
    dd isr_stub_%+i
%assign i i+1 
%endrep