#include "isr.h"
#include "idt.h"
#include "io.h"

#define NUM_OF_INTERRUPTS 32

ISRHandler ISRHandlers[NUM_OF_INTERRUPTS]; //*there are 256 interrupt vectors. TO-DO: add interrupts

extern void* isr_stub_table[]; //from isr_asm.asm

void ISR_Initialize()
{
    int i = 0;

    for(i = 0; i < NUM_OF_INTERRUPTS; i++)
    {
        idt_set_descriptor(i, isr_stub_table[i], 0x8E); // 0x8E = Interrupt Gate
    }
}

void ISR_RegisterHandler(int interrupt, ISRHandler handler)
{
    ISRHandlers[interrupt] = handler;
}