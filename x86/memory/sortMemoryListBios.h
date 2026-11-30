/*
-------------sort_memory_list_bios---------------------
this file sort the unsort list that contains the memory status we got from the bios
using int 0x15, eax= 0xE820 :D

https://wiki.osdev.org/Detecting_Memory_(x86)#BIOS_Function:_INT_0x15,_EAX_=_0xE820

First uint64_t = Base address
Second uint64_t = Length of "region" (if this value is 0, ignore the entry)
Next uint32_t = Region "type"
Type 1: Usable (normal) RAM
Type 2: Reserved - unusable
Type 3: ACPI reclaimable memory
Type 4: ACPI NVS memory
Type 5: Area containing bad memory
Next uint32_t = ACPI 3.0 Extended Attributes bitfield (if 24 bytes are returned, instead of 20)
Bit 0 of the Extended Attributes indicates if the entire entry should be ignored (if the bit is clear). This is going to be a huge compatibility problem because most current OSs won't read this bit and won't ignore the entry.
Bit 1 of the Extended Attributes indicates if the entry is non-volatile (if the bit is set) or not. The standard states that "Memory reported as non-volatile may require characterization to determine its suitability for use as conventional RAM."
The remaining 30 bits of the Extended Attributes are currently undefined.

sort the list, combine adjacent ranges of the same type, change any overlapping areas to the most restrictive type, and change any unrecognised "type" values to type 2.
Type 3 "ACPI reclaimable" memory regions may be used like (and combined with) normal "available RAM" areas as long as you're finished using the ACPI tables that are stored there (i.e. it can be "reclaimed").
Types 2, 4, 5 (reserved, ACPI non-volatile, bad) mark areas that should be avoided when you are allocating physical memory.
Treat unlisted regions as Type 2 -- reserved.
Your code must be able to handle areas that don't start or end on any sort of "page boundary"
*/
#ifndef SORTMEMORYLISTBIOS_H
#define SORTMEMORYLISTBIOS_H

#include "lib/stdint.h"
#include "lib/stdlib.h"

#define MEM_LIST_ADRRESS 0x504
#define MEM_LIST_SIZE_ADRRESS 0x500
#define ENTRY_SIZE_BYTES 24

#define USABLE_RAM_TYPE 1

#define PAGE_SIZE_BYTES 4096

#define BYTE_INTO_BIT 8

typedef struct __attribute__((packed)) e820_entry24_bytes
{
    uint64_t base_addr;
    uint64_t length;
    uint32_t type;
    uint32_t extended_attr;
} e820_entry24_bytes;

/*
a function to find the size of the table (24 x num of entries)
*/
uint32_t memory_bios_list_size(void);

/*
a function to sort the list we got from the bios :)
*/
void sort_bios_list(void);

/*
a function to find the highest usable RAM address
*/
uint64_t highest_RAM_address(const e820_entry24_bytes* entires, uint32_t tableSize);

/*
a function to calculate the size of the bitmap
*/
uint8_t* bitmap_size(void);

#endif