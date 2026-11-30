#include "pmm.h"
#include "sortMemoryListBios.h"

uint32_t bitmap_size()
{
    uint64_t highestAddress = highest_RAM_address((const e820_entry24_bytes*)MEM_LIST_ADRRESS, memory_bios_list_size());

    //adding PAGE_SIZE_BYTES - 1 to round up
    uint64_t totalPages = (highestAddress + PAGE_SIZE_BYTES - 1) / PAGE_SIZE_BYTES; 

    //adding 7 to round up the number
    uint32_t  bitmapSize = (uint32_t)(totalPages + 7) / BYTE_INTO_BIT; 
    
    return bitmapSize;
}

uint8_t* find_bitmap_address()
{
    //cast the raw physical address into a pointer to an array of the structs
    e820_entry24_bytes* list = (e820_entry24_bytes*)MEM_LIST_ADRRESS;
    uint32_t bitmapSize = bitmap_size();
    uint32_t numEntries = memory_bios_list_size() / ENTRY_SIZE_BYTES; 

    uint64_t startAddress = 0;
    uint64_t endAddress = 0;

    //using uint32_t variable bc each entry have 4 values
    uint32_t i = 0;

    for(i = 0; i < numEntries; i++)
    {
        if(list[i].type == USABLE_RAM_TYPE)
        {
            startAddress = list[i].base_addr;
            endAddress = startAddress + list[i].length;

            //to avoid kernel and bios memory
            if(startAddress < SAFE_HIGH_MEM_START)
            {
                startAddress = SAFE_HIGH_MEM_START; 
            }

            //check if the remaining region above 1MB is large enough for the bitmap
            if (endAddress > startAddress && (endAddress - startAddress) >= bitmapSize)
            {
                return ((uint8_t*)(uint32_t)startAddress);
            }
        }
    }
    return 0;
}

void bitmap_initialization();
