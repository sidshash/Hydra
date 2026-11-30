global ring3_entry_stub
extern tss_set_rsp0
;void ring3_entry_stub(uint64_t rip, uint64_t rsp, uint64_t kernel_rsp, uint64_t cr3);
;rdi, rsi, rdx, rcx
ring3_entry_stub:
    cli
    push 0x2
    popfq
    push rdi
    push rsi
    push rcx

    mov rdi, rdx
    call tss_set_rsp0

    pop rcx
    pop rsi
    pop rdi
    test rcx, rcx
    jz .skip_cr3
    mov cr3, rcx
.skip_cr3
    mov ax,  (8*4) | 3; data segment and cpl = 3
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    ;order of stack frame
    ;   [rsp + 32] = SS
    ;   [rsp + 24] = RSP (user stack)
    ;   [rsp + 16] = RFLAGS
    ;   [rsp + 8]  = CS
    ;   [rsp + 0]  = RIP (entry)
    push (8*4) | 3; ss
    push rsi      ; rsp
    push 0x02        ; rflags
    push 0x1B    ; cs
    push rdi      ; rip

    iretq

