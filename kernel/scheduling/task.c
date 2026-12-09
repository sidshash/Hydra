#include <scheduling/task.h>
#include <mm/vmm.h>
#include <mm/pmm.h>
#include <kernel/string.h>
#include <kernel/tty.h>

#define USER_START 0x0ULL

void test_task_entry()
{
    __asm__ volatile(
        "cli\n"
        "hlt");
}

Task task_create()
{
    uintptr_t cur = USER_START;
    Task task;
    // sabse pehle page table banayenge
    uintptr_t task_page_table = vmm_generate_task_page_table();
    k_puts("task table generated\n");
    task.cr3 = task_page_table;
    task.rsp = vmm_alloc_user_stack(task_page_table, &cur);
    task.kernel_rsp = vmm_alloc_kernel_stack();
    // instructions ki space allocate krke waha temporary instruction daal de rahe hain for the time being
    uintptr_t text_segment_cur = cur;
    uintptr_t text_segment = vmm_alloc(task_page_table, &cur);
    uint8_t instructions[] = {
        0x48, 0xC7, 0xC0, 0x01, 0x00, 0x00, 0x00, // mov rax, 1
        0xCD, 0x80,                               // int 0x80
        0xEB, 0xFE                                // jmp $ (infinite loop after iretq)
    };
    memcpy((void *)phys_to_virt(text_segment), instructions, sizeof(instructions));
    task.rip = text_segment_cur;
    return task;
}

void user_task();