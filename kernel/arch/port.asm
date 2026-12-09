global inb
global outb
global io_wait

inb:
    mov dx, di
    xor rax, rax
    in al, dx 
    ret

outb:
    mov dx, di
    mov al, sil
    out dx, al 
    ret

io_wait:
    mov dx, 0x80
    mov al, 0
    out dx, al
    ret
