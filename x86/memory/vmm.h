/*
----------virtual memory manager-------------
*/
/*
implement virtual memory using paging we need to implement 2 tables.
page directory & page table.
each page directory handler points to a page table that represents virtual addresses.
*/
#ifndef VMM_H
#define VMM_H

#include "lib/stdint.h"

#define ENTRIES 1024

// TO-DO! PSE is a feature in x86 microprocessors that allows pages more then 4KB in size. This allows the x86 architecture to support 4MB page sizes (Also called "huge pages" or "large pages") along side 4KB pages.

/*
a function to load CR3 register with the address of the page directory and to set the paging and protection bits of CR0 register(privilage register)
*/
void __attribute__((cdecl))enable_paging(uint32_t page_directory_address);
void enable_paging (uint32_t page_directory_address);

/*
a function to allocate page directory and page table
arguments- none
returns- page directory address
*/
uint32_t allocating_first_pd_pt(void);

#endif