#include <scheduling/task.h>
#include <mm/vmm.h>
#include <mm/pmm.h>
#include <stdint.h>
#include <kernel/string.h>
#include <kernel/tty.h>

typedef struct {
    uint64_t rip;
    uint64_t rsp;
    uint64_t ss;
    uint64_t kernel_rsp;
    uint64_t cr3;
} Task;

static Task tasks[1024] = {0};

void test_task_entry(){

}

void task_start(){
    //sabse pehle page table banayenge
    uintptr_t task_page_table = vmm_generate_task_page_table();
    k_puts("task table generated\n");
    tasks[0] = (Task){
        .cr3 = task_page_table,
        .rsp = vmm_alloc_user_stack(task_page_table),
        .kernel_rsp = vmm_alloc_kernel_stack(),
        .ss = 0x0ULL,
        .rip = (uintptr_t) test_task_entry
    };
    
}

void user_task();