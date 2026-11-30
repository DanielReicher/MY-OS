#include "sortMemoryListBios.h"

uint32_t memory_bios_list_size()
{
    // Read the first 16-bit value at the EBDA address (size in KiB)
    uint16_t size_bytes = *(volatile uint16_t*)MEM_LIST_SIZE_ADRRESS;
    return size_bytes;
}

void sort_bios_list()
{   
    //cast the raw physical address into a pointer to an array of the structs
    e820_entry24_bytes *list = (e820_entry24_bytes*) MEM_LIST_ADRRESS;
    uint32_t numEntries = memory_bios_list_size() / ENTRY_SIZE_BYTES;
    
    uint64_t highestAddress = 0;
    uint64_t endAddress = 0;

    //using uint32_t variable bc each entry have 4 values
    uint32_t i = 0;
    uint32_t j = 0;

    for(i = 0; i < numEntries; i++)
    {
        for(j = 0; (j + 1) < (numEntries - 1); j++)
        {
            if(list[j].base_addr > list[j+1].base_addr)
            {
                e820_entry24_bytes temp = list[j];
                list[j] = list[j+1];
                list[j+1] = temp;
            }
        }
    }
}

uint64_t highest_RAM_address(const e820_entry24_bytes* entires, uint32_t tableSize)
{
    uint32_t numEntries =  tableSize / ENTRY_SIZE_BYTES; //calc the num of entries
    
    uint64_t highestAddress = 0;
    uint64_t endAddress = 0;

    //using uint32_t variable bc each entry have 4 values
    uint32_t i = 0;

    for(i = 0; i < numEntries; i++)
    {
        if(entires[i].type == USABLE_RAM_TYPE )
        {
            endAddress = entires[i].base_addr + entires[i].length;
            if(endAddress > highestAddress)
            {
                highestAddress = endAddress;
            }
        }
    }
    return highestAddress;
}

uint8_t* bitmap_size()
{
    uint64_t highestAddress = highest_RAM_address((const e820_entry24_bytes*)MEM_LIST_ADRRESS, memory_bios_list_size());
    uint64_t totalPages = highestAddress / PAGE_SIZE_BYTES;
    uint8_t  bitmapSize = (totalPages + 7) / BYTE_INTO_BIT; //adding 7 to round up the number

    return bitmapSize;

}