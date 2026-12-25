[bits 32]
global enable_paging
enable_paging:
    mov eax, [esp + 4] ;load the physical address of the page directory
    mov cr3, eax
    
    mov eax, cr0
    or eax, 0x80000001 ;set bit 31 (PG - paging enable)
    mov cr0, eax