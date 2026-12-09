#include <mm/vmm.h>
#include <mm/pmm.h>
#include <kernel/tty.h>
#include <kernel/string.h>

#define MAX_PAGE_TABLE_SIZE 512
#define PTE_PRESENT (1ULL << 0)
#define PTE_RW (1ULL << 1)
#define PTE_USER (1ULL << 2)
#define MAX_TASKS 10

uintptr_t __attribute__((aligned(4096))) pl4[MAX_PAGE_TABLE_SIZE] = {0};

extern uintptr_t kernel_start[];
extern uintptr_t kernel_end[];
extern uintptr_t KERNEL_VMA[];

static uintptr_t free_stack_bases[MAX_TASKS];

uintptr_t above_hhdma_cur = 1;

static uintptr_t next(uintptr_t *current_table, uint16_t idx, uint8_t flags)
{
    if (!(current_table[idx] & PTE_PRESENT))
    {
        uint64_t frame = pmm_alloc();
        memset((void *)(frame + (uintptr_t)KERNEL_VMA), 0, 4096);
        current_table[idx] = frame | flags;
    }
    return (uintptr_t)(current_table[idx] & ~0xfffULL);
}

void vmm_map_page(uintptr_t* table, uintptr_t virtual_address, uintptr_t physical_address, uint8_t flags)
{


    uint16_t pl4i = (virtual_address >> 39) & 0x1FF;
    uint16_t pl3i = (virtual_address >> 30) & 0x1FF;
    uint16_t pl2i = (virtual_address >> 21) & 0x1FF;
    uint16_t pl1i = (virtual_address >> 12) & 0x1FF;


    uintptr_t *pl3 = (uintptr_t *)(next(table, pl4i, flags) + (uintptr_t)KERNEL_VMA);
    uintptr_t *pl2 = (uintptr_t *)(next(pl3, pl3i, flags) + (uintptr_t)KERNEL_VMA);
    uintptr_t *pl1 = (uintptr_t *)(next(pl2, pl2i, flags) + (uintptr_t)KERNEL_VMA);

    pl1[pl1i] = (physical_address & ~0xfffULL) | flags;
}

static void init_kernel_pages()
{
    uintptr_t phys = (uintptr_t)kernel_start & ~0xfffULL;
    uintptr_t end = ((uintptr_t)kernel_end + 0xfffULL) & ~0xfffULL;

    while (phys < end)
    {
        vmm_map_page(pl4, phys + (uintptr_t)KERNEL_VMA, phys, PTE_PRESENT | PTE_RW);
        phys += 0x1000ULL;
    }

    // vga buffer ka page bhi map karna hai kyuki wo 1mb se niche aata
    vmm_map_page(pl4, (uintptr_t)0xb8000ULL + (uintptr_t)KERNEL_VMA, (uintptr_t)0xb8000ULL, PTE_PRESENT | PTE_RW);

    k_puts("kernel pages initialised\n");
}

void load_paging_table()
{
    uintptr_t phys_addr = (uintptr_t)pl4 - (uintptr_t)KERNEL_VMA;
    __asm__ volatile("mov cr3, %0" ::"r"(phys_addr) : "memory");
    tty_set_buffer_ptr((uintptr_t)KERNEL_VMA);
    k_puts("global page table loaded\n");
}

void init_hhdm_pages()
{
    uintptr_t start = ((uintptr_t)kernel_end + 0xfffULL) & ~0xfffULL;
    uintptr_t end = pmm_get_usable_memory_high();


    while (start < end)
    {

        vmm_map_page(pl4, start + (uintptr_t)KERNEL_VMA, start, PTE_PRESENT | PTE_RW);
        start += 0x1000ULL;
    }

    k_puts("higher half direct memory mapped\n");
}

void vmm_init()
{
    init_kernel_pages();
    init_hhdm_pages();
    above_hhdma_cur = pmm_get_usable_memory_high() + (uintptr_t) KERNEL_VMA;
    load_paging_table();
}

uintptr_t phys_to_virt(uintptr_t phys){
    return phys + (uintptr_t)KERNEL_VMA;
}

uintptr_t vmm_alloc(uintptr_t table, uintptr_t *cur)
{
    uintptr_t frame = pmm_alloc();
    memset((void *)phys_to_virt(frame), 0, 4096);
    vmm_map_page((uintptr_t *)phys_to_virt(table), *cur, frame, PTE_RW | PTE_PRESENT | PTE_USER);
    *cur += 4 * 1024;
    return frame;
}

uintptr_t vmm_alloc_kernel_stack(){
    // 8KB stack = 2 page
    for (int i = 0; i < 2; i++)
    {
        uintptr_t frame = pmm_alloc();
        memset((void *)phys_to_virt(frame), 0, 4096);
        vmm_map_page((uintptr_t *)pl4, above_hhdma_cur, frame, PTE_RW | PTE_PRESENT);
        above_hhdma_cur += 4 * 1024;
    }
    return above_hhdma_cur;
}

uintptr_t vmm_alloc_user_stack(uintptr_t table, uintptr_t* virt)
{
    // 16KB stack = 4 page
    for (int i = 0; i < 4; i++)
    {
        uintptr_t frame = pmm_alloc();
        memset((void *)phys_to_virt(frame), 0, 4096);
        vmm_map_page((uintptr_t *)phys_to_virt(table), *virt, frame, PTE_RW | PTE_PRESENT | PTE_USER);
        *virt += 4 * 1024;
    }
    //copy kernel 
    memcpy(&((uintptr_t*)phys_to_virt(table))[256], &pl4[256], 256*8);
    return *virt;
}

uintptr_t vmm_generate_task_page_table()
{
    uintptr_t task_pl4 = pmm_alloc(); // 4KB frame
    uintptr_t* virt_pl4 = (uintptr_t*)phys_to_virt(task_pl4);

    // clean newly allocated frame
    memset((void *)virt_pl4, 0, 4096);

    // map kerne ki jarurat nahi h kyuki hhdm active hai

   // phys address return karna h kyuki cr3 phys address leta hai
    return task_pl4;
}
