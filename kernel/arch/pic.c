#include <arch/port.h>


#define PIC_1_COMMAND 0x20
#define PIC_1_DATA 0x21
#define PIC_2_COMMAND 0xA0
#define PIC_2_DATA 0xA1
#define END_OF_INTERRUPTS 0x20

void init_IRQ(){

}

void pic_send_EOI(uint8_t irq)
{
    if (irq >= 8)
    {
        outb(PIC_2_COMMAND, END_OF_INTERRUPTS);
    }
    outb(PIC_1_COMMAND, END_OF_INTERRUPTS);
}
