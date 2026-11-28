#pragma once
#include <stdint.h>

void vmm_init();
void vmm_free();
uintptr_t vmm_generate_task_page_table();
uintptr_t vmm_alloc_user_stack(uintptr_t* table);
uintptr_t vmm_alloc_kernel_stack();
