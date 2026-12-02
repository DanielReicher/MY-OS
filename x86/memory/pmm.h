/*
-------------------------physical memory manager--------------------------
*/
#ifndef PMM_H
#define PMM_H

#include "lib/stdint.h"

#define PAGE_SIZE_BYTES 4096
#define BYTE_INTO_BIT 8

#define SAFE_HIGH_MEM_START 0x100000ULL //the ULL tells the compiler to treat it as unsigned long long

#define TAKEN 0xFF //0xFF in binary is 11111111
#define FREE 0x00 //0x00 in binary is 00000000

/*
a function to calculate the size of the bitmap in bytes
*/
uint32_t bitmap_size(void);

/*
a function to look for a free space that is large enough to store the bitmap
arguments- none
returns- the start address if there is enough space, if not returns 0
*/
uint8_t* find_bitmap_address();

/*
marks the bit to free (0)
*/
void bitmap_clear(uint64_t bit);

/*
marks the bit to taken (1)
*/
void bitmap_set(uint64_t bit);

/*
a function to initialize the bitmap 
*/
void bitmap_initialization(void);

/*
a function to find a free page and set it as taken
arguments- none
returns-the address of the page we allocate, 0 if there is no free space
*/
void* bitmap_alloc_page(void);

/*
a function to free a wanted page
arguments- address
returns- do not returns
*/
void bitmap_free_page(void* address);

#endif