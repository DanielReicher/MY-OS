#include "idt.h"

__attribute__((aligned(0x10)))
static idt_entry_t idt[256]; // Create an array of IDT entries; aligned for performance

static idtr_t idtr;

static bool vectors[IDT_MAX_DESCRIPTORS ]; //number of IDT's entries

void idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags)
{
    idt_entry_t* descriptor = &idt[vector]; //get the IDT entry
    descriptor ->isr_low = (uint32_t)isr & 0xFFFF; //store the lower 16 bits of the ISR address
    descriptor -> kernel_cs = 0x08; //GDT offset, set the kernel code segment selector from the GDT
    descriptor -> attributes = flags; //set the gate type and access permissions
    descriptor -> isr_high = (uint32_t)isr >> 16; //store the upper 16 bits of the ISR address
    descriptor -> reserved = 0; //clear the reserved field

    vectors[vector] = true;
}

void idt_init()
{
    idtr.base = (uintptr_t)&idt[0]; //set the base address of the IDT
    idtr.limit = (uint16_t)sizeof(idt_entry_t)* IDT_MAX_DESCRIPTORS - 1; //set the IDT size 

    __asm__ volatile ("lidt %0" : : "m"(idtr)); // load the new IDT
}