#include "vmm.h"
#include "pmm.h"
#include "lib/stdio.h"

void allocating_enabling_pd_pt(void)
{
    uint32_t* page_directory = bitmap_alloc_page();

    if (page_directory == NULL)
    {
        return;
    }

    for (int i = 0; i < ENTRIES; i++)
    {
        //mark all page directory entries as not present
        page_directory[i] = 0x00000002;
    }

    uint32_t* first_page_table = bitmap_alloc_page();

    if (first_page_table == NULL)
    {
        bitmap_free_page(page_directory);
        return;
    }

    for (uint32_t i = 0; i < ENTRIES; i++)
    {
        //map each virtual page to the corresponding physical page
        first_page_table[i] = (i * PAGE_SIZE_BYTES) | 0x3;
    }

    //get the physical address of the first page table
    uint32_t page_table_address = (uint32_t)(uintptr_t)first_page_table;

    //connect the first page table to the first page directory entry
    page_directory[0] = (page_table_address & 0xFFFFF000) | 0x3;


    //enabling paging
    enable_paging(*page_directory);
}
