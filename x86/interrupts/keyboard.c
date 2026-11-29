/*
------------------keyboard driver---------------------------
*/

#include "keyboard.h"
#include "irq.h"
#include "io.h"
#include "isr.h"
#include "../lib/stdint.h"

#define KEYBOARD_DATA_PORT 0x60 

static const char scancode_to_ascii[] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

void Keyboard_Initialize()
{
    IRQ_registerHandler(1, Keyboard_Handler); //IRQ 1 = Keyboard
}

void Keyboard_Handler(Registers* regs)
{
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);

    //bit 7 == 0 means key pressed (ignore key release)
    if(!(scancode & 0x80))
    {
        if(scancode < sizeof(scancode_to_ascii) && scancode_to_ascii[scancode])
        {
            char str[2] = {scancode_to_ascii[scancode], '\0'};
            puts(str);
        }
    }
}