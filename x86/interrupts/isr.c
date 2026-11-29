#include "lib/stdio.h"
#include "isr.h"
#include "idt.h"
#include "io.h"

#define NUM_OF_INTERRUPTS 48
#define UNHANDLED_EXCEPTIONS 32

#define INTERRUPT_GATE 0x8E

ISRHandler ISRHandlers[NUM_OF_INTERRUPTS]; //*there are 256 interrupt vectors. TO-DO: add interrupts

extern void* isr_stub_table[]; //from isr_asm.asm

void ISR_Initialize()
{
    int i = 0;

    for(i = 0; i < NUM_OF_INTERRUPTS; i++)
    {
        idt_set_descriptor(i, isr_stub_table[i], INTERRUPT_GATE); 
    }
}

void ISR_RegisterHandler(int interrupt, ISRHandler handler)
{
    ISRHandlers[interrupt] = handler;
}

void ISR_exception_handler(Registers* regs)
{
    if(ISRHandlers[regs->interrupt] != NULL)
    {
        //look up the registered driver/handler for this interrupt vector and invoke it, passing the CPU registers state
        ISRHandlers[regs->interrupt](regs); 
    }
    else if(regs->interrupt < UNHANDLED_EXCEPTIONS)
    {
        //TO-DO: add more else if and else for kernel panic
        for(;;); // Halt CPU
    }
}