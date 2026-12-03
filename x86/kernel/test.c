#include "lib/stdint.h"
#include "lib/stdlib.h"
#include "interrupts/keyboard.h"
#include "interrupts/idt.h"
#include "interrupts/isr.h"
#include "interrupts/irq.h"
#include "memory/sortMemoryListBios.h"
#include "memory/pmm.h"

#define VGA_ADDR ((unsigned char*)0xB8000)
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

#define KERNEL_MSG "HELLO FROM THE KERNEL\nbios's memory map table size:\n"
#define CYAN_ON_BLACK 0x0B
#define WHITE_ON_BLACK 0x0f

#define DECIMAL_BASE 10

void clear_screen();

void puts (const char *str);

static unsigned int vga_index = 0;

void test_PMM(void);

void _start(void) 
{
    const char *str = KERNEL_MSG;

    clear_screen();
    puts(str);

    char buffer[50];
    uint32_t size_bytes = memory_bios_list_size();
    itoa(size_bytes, buffer, DECIMAL_BASE);

    puts(buffer);
    puts("\n");

    bitmap_initialization();
    test_PMM();

    idt_init();
    ISR_Initialize();
    IRQ_initialize();
    Keyboard_Initialize();

    asm volatile ("sti"); //enable hardware interrupts

    puts("Keyboard ready! Type something:\n");

    while (1) {
        asm (
            "hlt"
        );
    }

    return;
}

void clear_screen()
{
    char *vga_addr = VGA_ADDR;
    unsigned int i = 0;

    while( i < VGA_WIDTH * VGA_HEIGHT * 2)
    {
        vga_addr[i] = 0;
        vga_addr[i+1] = WHITE_ON_BLACK;
        i = i+2;
    }
    vga_index = 0; //to print in the start of the screen
}

void puts(const char *str)
{
    char *vga_addr = VGA_ADDR;
    unsigned int j = 0;
    unsigned int row = 0;

    while(str[j] != '\0')
    {
        if(str[j] == '\n')
        {
            row = vga_index /(VGA_WIDTH * 2);
            vga_index = (row + 1) * VGA_WIDTH * 2;
            j++;
            continue;
        }
        
        vga_addr[vga_index] = str[j];
        vga_addr[vga_index+1] = CYAN_ON_BLACK;
        vga_index = vga_index+2;
        j++;
    }

}

void test_PMM()
{
    puts("testing PMM\n");

    void* p1 = bitmap_alloc_page();
    void* p2 = bitmap_alloc_page();

    char buffer[32];

    puts("p1: ");
    itoa((uint32_t)(uintptr_t)p1, buffer, DECIMAL_BASE);
    puts(buffer);

    puts("\np2: ");
    itoa((uint32_t)(uintptr_t)p2, buffer, DECIMAL_BASE);
    puts(buffer);

    uint32_t* ptr = (uint32_t*)p1;
    *ptr = 0x12345678;
    if(*ptr == 0x12345678)
    {
        puts("\nmemory read & write works!\n");
    }

    bitmap_free_page(p1);
    void* p3 = bitmap_alloc_page();
    puts("p3 after freeing p1: ");
    itoa((uint32_t)(uintptr_t)p3, buffer, DECIMAL_BASE);
    puts(buffer);
    puts("\n");

    if (p1 == p3 && ((uintptr_t)p2 - (uintptr_t)p1) == 0x1000)
    {
        puts("PMM TEST PASSED!\n");
    }
    else
    {
        puts("PMM TEST FAILED!\n");
    }
}
