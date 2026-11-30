#pragma once
#include <stdint.h>

typedef struct {
    uint64_t rip;
    uint64_t rsp;
    uint64_t kernel_rsp;
    uint64_t cr3;
} Task;

Task task_create();