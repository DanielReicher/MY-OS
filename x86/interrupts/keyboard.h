/*
------------------keyboard driver---------------------------
*/
#include "isr.h"

#ifndef KEYBOARD_H
#define KEYBOARD_H

//declare puts from main kernel file
extern void puts(const char *str);

void Keyboard_Initialize(void);

void Keyboard_Handler(Registers* regs);

#endif