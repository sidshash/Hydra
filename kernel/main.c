#include <kernel/tty.h>
#include <arch/idt.h>
#include <scheduling/tss.h>
#include <arch/gdt.h>
#include <mm/pmm.h>
#include <mm/vmm.h>
#include <arch/multiboot_parser.h>
#include <scheduling/scheduler.h>
#include <drivers/core.h>


void kernel_main(uint32_t multiboot_magic, uint32_t multiboot_index){

    //set color and clear screen before printing anything
    k_set_color((uint8_t) VGA_COLOR_WHITE | VGA_COLOR_BLACK << 4);
    k_clear();
    
    idt_init();

    parse_multiboot_structure(multiboot_index);
    
    pmm_init();
    vmm_init();
    
    tss_init(); // initiate this before becsuse gdt loads it
    gdt_init();

    //initcalls
    run_initcalls();
    
    //task testing remove later
    schedular_init();

    
    k_puts("Welcome to Hydra!\n");

    if(sizeof(void* ) == 8) {
        k_puts("Running in 64-bit Long Mode\n"); 
    }


}
