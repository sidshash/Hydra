
#define MAX_TASKS 10
#include <scheduling/task.h>
#include <kernel/tty.h>
static Task tasks[MAX_TASKS] = {0};

extern void ring3_entry_stub(uint64_t rip, uint64_t rsp, uint64_t kernel_rsp, uint64_t cr3);

static void run(){
        ring3_entry_stub(tasks[0].rip, tasks[0].rsp, tasks[0].kernel_rsp, tasks[0].cr3);
}

void schedular_init(){
    tasks[0] = task_create();
    k_puts("Schedular Initiated\nStarting Tasks\n");
    run();
}

