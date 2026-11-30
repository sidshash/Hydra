#include <kernel/tty.h>

typedef struct {
    uint64_t rax;
    uint64_t rip;
    uint64_t cs;
    uint64_t rflags;
    uint64_t rsp;
    uint64_t ss;
} __attribute__((packed)) SYSCALL_FRAME;

void systemcall_handler(SYSCALL_FRAME* syscall_frame){

    k_puts("systemcall: \nrax: ");
    k_puti(syscall_frame->rax);
    __asm__ volatile(
        "cli\n"
        "hlt"
    );
}