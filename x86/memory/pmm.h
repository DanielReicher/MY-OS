/*
-------------------------physical memory manager--------------------------
*/
#ifndef PMM_H
#define PMM_H

#include "lib/stdint.h"

#define PAGE_SIZE_BYTES 4096
#define BYTE_INTO_BIT 8

#define SAFE_HIGH_MEM_START 0x100000ULL //the ULL tells the compiler to treat it as unsigned long long

/*
a function to calculate the size of the bitmap in bytes
*/
uint32_t bitmap_size(void);

/*
a function to look for a free space that is large enough to store thr bitmap
returns- the start address if there is enough space, if not returns 0
*/
uint8_t* find_bitmap_address(void);

/*
a function to initialize the bitmap
*/
void bitmap_initialization(void);

#endif