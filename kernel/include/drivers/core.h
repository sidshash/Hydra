#pragma once

typedef void (*initcall_t)(void);

#define REGISTER_DRIVER(fn) \
    __attribute__((used, section(".initcalls"))) \
    static const initcall_t __initcall_##fn = (fn);

void run_initcalls(void);
