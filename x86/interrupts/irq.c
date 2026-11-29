#include "irq.h"
#include "pic.h"
#include "isr.h"
#include "lib/stdio.h"

#define HANDLERS 16 //8 from slave pic + 8 from master pic = 16
#define PIC_REMAP_OFFSET 32

static IRQHandler IRQHandlers[HANDLERS];

void IRQ_initialize(void)
{
    int i = 0;
    for( i = 0; i < HANDLERS; i++ )
    {
        IRQHandlers[i] = 0;
    }

    //remap PIC so IRQs 0-15 map to IDT vectors 32-47
    PIC_remap(PIC_REMAP_OFFSET, PIC_REMAP_OFFSET + 8);

    PIC_disable();

    //register IRQ_handler in the ISR table for vectors 32-47
    for(int i = 0; i < HANDLERS; i++)
    {
        ISR_RegisterHandler(PIC_REMAP_OFFSET + i, IRQ_handler);
    }
}

void IRQ_registerHandler(int irq, IRQHandler handler)
{
    if(irq < 0 || irq >= 16)
    {
        return;
    }

    IRQHandlers[irq] = handler;

    IRQ_clear_mask(irq); //enable this irq

    if(irq >= 8)
    {
        IRQ_clear_mask(CASCADE_IRQ); //irq2
    }
}

void IRQ_handler(Registers* regs)
{
    int irq = regs->interrupt - PIC_REMAP_OFFSET;

    if(irq >= 0 && irq < HANDLERS && IRQHandlers[irq] != 0)
    {
        // Invoke the registered driver handler (e.g., IRQ 1 -> Keyboard)
        IRQHandlers[irq](regs);
    }

    //notify the PIC that the interrupt has been handled
    PIC_sendEOI(irq);
}