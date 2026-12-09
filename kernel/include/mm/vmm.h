#pragma once
#include <stdint.h>

void vmm_init();
uintptr_t vmm_alloc(uintptr_t table, uintptr_t* cur);
void vmm_free();
void vmm_map_page(uintptr_t* table, uintptr_t virtual_address, uintptr_t physical_address, uint8_t flags);
uintptr_t vmm_generate_task_page_table();
uintptr_t vmm_alloc_user_stack(uintptr_t table, uintptr_t* cur);
uintptr_t vmm_alloc_kernel_stack();
uintptr_t phys_to_virt(uintptr_t phys);

