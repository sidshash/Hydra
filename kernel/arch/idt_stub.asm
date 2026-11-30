global idt_stub

extern exception_handler

extern systemcall_handler

idt_stub:

%macro ISR_NOERR 1
global isr_stub_%1
isr_stub_%1:
    push qword 0;  dummy error
    push qword %1; 
    jmp common_isr
%endmacro

%macro ISR_ERR 1
global isr_stub_%1
isr_stub_%1:
    push qword %1; 
    jmp common_isr
%endmacro

ISR_NOERR 0
ISR_NOERR 1
ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7
ISR_ERR 8
ISR_NOERR 9
ISR_ERR 10
ISR_ERR 11
ISR_ERR 12
ISR_ERR 13
ISR_ERR 14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR 17
ISR_NOERR 18
ISR_NOERR 19
ISR_NOERR 20
ISR_ERR 21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_ERR 29
ISR_ERR 30
ISR_NOERR 31

;system call stub
global isr_stub_128
isr_stub_128:
    push rax
    mov rdi, rsp
    call systemcall_handler
    add rsp, 8
    iretq

common_isr:
    mov rbx, rsp            ; rbx = exact pointer to INTERRUPT_FRAME [int_no, err_code, rip, ...]
    and rsp, -16            ; align RSP to 16 bytes
    sub rsp, 8              ; keep RSP 16-byte aligned right before 'call' (since 'call' pushes 8 bytes)

    mov rdi, rbx            ; pass &INTERRUPT_FRAME in rdi
    call exception_handler

    mov rsp, rbx            ; restore exact stack pointer to int_no
    add rsp, 16             ; pop int_no and err_code
    iretq
