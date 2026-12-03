#include "pmm.h"
#include "sortMemoryListBios.h"

static uint8_t* bitmap = 0;

uint32_t bitmap_size()
{
    uint64_t highestAddress = highest_RAM_address((const e820_entry24_bytes*)MEM_LIST_ADRRESS, memory_bios_list_size());

    //adding PAGE_SIZE_BYTES - 1 to round up
    uint64_t totalPages = (highestAddress + PAGE_SIZE_BYTES - 1) / PAGE_SIZE_BYTES; 

    //adding 7 to round up the number
    uint32_t  bitmapSize = ((uint32_t)(totalPages + 7) / BYTE_INTO_BIT); 
    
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


void bitmap_set(uint64_t bit)
{
    //finding the byte in the bitmap array contains this bit
    uint64_t byteIndex = bit / BYTE_INTO_BIT;

    //finding the bit position inside that byte
    uint8_t  bitOffset = (uint8_t)(bit % BYTE_INTO_BIT);

    //shift 1 to the target position and use bitwise OR to turn that bit ON
    bitmap[byteIndex] |= (1 << bitOffset);
}

void bitmap_clear(uint64_t bit)
{
    //finding the byte in the bitmap array contains this bit
    uint64_t byteIndex = bit / BYTE_INTO_BIT;

    //finding the bit position inside that byte
    uint8_t  bitOffset = (uint8_t)(bit % BYTE_INTO_BIT);

    //creating a mask with 0 at the target position and 1 everywhere else (~)
    //then useing a bitwise AND to turn that specific bit OFF
    bitmap[byteIndex] &= ~(1 << bitOffset);
}

void bitmap_initialization()
{
    //sorting the memory list we got from the bios
    sort_bios_list();

    const e820_entry24_bytes* list = (const e820_entry24_bytes*)MEM_LIST_ADRRESS;
    uint32_t numEntries = memory_bios_list_size() / ENTRY_SIZE_BYTES;

    uint32_t bitmapSize = bitmap_size();
    bitmap= find_bitmap_address();

    uint64_t highestAddress = highest_RAM_address((const e820_entry24_bytes*)MEM_LIST_ADRRESS, memory_bios_list_size());

    //adding PAGE_SIZE_BYTES - 1 to round up
    uint64_t totalPages = (highestAddress + PAGE_SIZE_BYTES - 1) / PAGE_SIZE_BYTES; 

    uint64_t pageStart = 0;
    uint64_t pageEnd = 0;
    uint64_t pageCount = 0;

    uint32_t i = 0;
    uint64_t j = 0;

    if(bitmap == 0) //if there is no safe space for the bitmap
    {
        return;
    }

    for(i = 0; i < bitmapSize; i++)
    {
        bitmap[i] = TAKEN; //initialize all the space to taken
    }
    
    for(i = 0; i < numEntries; i++)
    {
        if(list[i].type == USABLE_RAM_TYPE)
        {
            //round up 
            pageStart = (list[i].base_addr + PAGE_SIZE_BYTES - 1) / PAGE_SIZE_BYTES; 
            pageEnd = (list[i].base_addr + list[i].length) / PAGE_SIZE_BYTES;

            for(j = pageStart; j < pageEnd && j < totalPages; j++)
            {
                bitmap_clear(j); //set all the page as free
            }
        }
    }

    //set all the space by the bios and kernel as taken
    for(j = 0; j < (SAFE_HIGH_MEM_START / PAGE_SIZE_BYTES); j++)
    {
        bitmap_set(j);
    }

    //set all the space of the bitmap as taken
    pageStart = ((uint32_t)bitmap) / PAGE_SIZE_BYTES;
    pageCount = (bitmapSize + PAGE_SIZE_BYTES - 1) / PAGE_SIZE_BYTES;

    for ( i = 0; i < pageCount; i++)
    {
        bitmap_set(pageStart + i);
    }
}

void* bitmap_alloc_page()
{
    uint32_t bitmapSize = bitmap_size();
    uint64_t page = 0;
    uint64_t i = 0;
    uint8_t j = 0;

    for(i = 0; i < bitmapSize; i++)
    {
        //if the byte is not taken, meaning there is at least 1 free page
        if (bitmap[i] != TAKEN)
        {
            for(j = 0; j < BYTE_INTO_BIT; j++)
            {
                if((bitmap[i] & ( 1U << j)) == 0) //if this bit is free
                {
                    page = ((uint64_t)i * BYTE_INTO_BIT) + j;
                    bitmap_set(page); //mark this page as taken

                    return (void*)(uintptr_t)(page * PAGE_SIZE_BYTES);
                }
            }
        } 
    }
    return 0;
}

void bitmap_free_page(void* address)
{
    if (address == 0)
    {
        return;
    }

    uint64_t pageIndex = (uintptr_t)address / PAGE_SIZE_BYTES;
    bitmap_clear(pageIndex);
}
