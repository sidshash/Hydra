#include <drivers/core.h>
#include <stdint.h>

extern initcall_t __initcalls_start[];
extern initcall_t __initcalls_end[];

void run_initcalls(){
    initcall_t *fn = __initcalls_start;
    while(fn < __initcalls_end){
        (*fn)();
        fn++;
    }
}