#include <scheduling/task.h>
#include <mm/vmm.h>
#include <mm/pmm.h>
#include <kernel/string.h>
#include <kernel/tty.h>


void test_task_entry(){
    __asm__ volatile(
        "cli\n"
        "hlt"
    );
}

Task task_create(){
    Task task;
    //sabse pehle page table banayenge
    uintptr_t task_page_table = vmm_generate_task_page_table();
    k_puts("task table generated\n");
    task = (Task){
        .cr3 = task_page_table,
        .rsp = vmm_alloc_user_stack(task_page_table),
        .kernel_rsp = vmm_alloc_kernel_stack(),
        .rip = (uintptr_t) test_task_entry
    };

    return task;
    
}

void user_task();