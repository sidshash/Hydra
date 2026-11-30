global load_gdt

load_gdt:
    lgdt [rdi];  first argument -> address of gdt 
    call .reload_segments
    pop rax
    push 0x08
    push rax
    retfq

.reload_segments:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov fs, ax
    mov gs, ax
    call .load_tss
    ret

.load_tss:
    mov ax, 0x28
    ltr ax
    ret
