#include <drivers/ps2.h>
#include <drivers/core.h>
#include <arch/port.h>
#define DATA    0x60
#define STATUS  0x64
#define COMMAND 0x64

#define DISABLE_FIRST_PS2_PORT 0xAD
#define DISABLE_SECOND_PS2_PORT 0xA7

void ps2_driver_init(){
    outb(COMMAND, DISABLE_FIRST_PS2_PORT);
    outb(COMMAND, DISABLE_SECOND_PS2_PORT);
}

REGISTER_DRIVER(ps2_driver_init);