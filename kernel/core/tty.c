#include <kernel/tty.h>
#include <kernel/string.h>
#ifdef DEBUG


#define VGA_WIDTH 80 
#define VGA_HEIGHT 25

struct Char {
	uint8_t character;
	uint8_t color;
};

static volatile struct  Char* buffer = (struct Char*) 0xB8000;



static uint8_t curr_color = VGA_COLOR_WHITE;
static uint8_t curr_row = 0;
static uint8_t curr_col = 0;

static void terminal_scroll(void)
{
    size_t row_bytes = VGA_WIDTH * sizeof(struct Char);

    memcpy(&buffer[0], &buffer[VGA_WIDTH], (VGA_HEIGHT - 1) * row_bytes);

    struct Char blank = { .character = ' ', .color = curr_color };
    for (int x = 0; x < VGA_WIDTH; x++)
    {
        buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = blank;
    }

    curr_row = VGA_HEIGHT - 1;
    curr_col = 0;
}

void k_putc(char c)
{
    if (c == '\n')
    {
        curr_col = 0;
        curr_row++;
        if (curr_row >= VGA_HEIGHT)
        {
            terminal_scroll();
        }
        return;
    }

    if (curr_row >= VGA_HEIGHT)
    {
        terminal_scroll();
    }

    buffer[curr_row * VGA_WIDTH + curr_col] = (struct Char){ (uint8_t)c, curr_color };

    curr_col++;
    if (curr_col == VGA_WIDTH)
    {
        curr_col = 0;
        curr_row++;

        if (curr_row >= VGA_HEIGHT)
        {
            terminal_scroll();
        }
    }
}

void k_set_color(uint8_t color){
    curr_color = color;
}

void k_clear(){
    struct Char c = {' ', curr_color};

    for(size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++){
        buffer[i] = c;
    }
}

void k_puts(const char* s){
    size_t i = 0;
    while(s[i]){
        k_putc(s[i]);
        i++;
    }
}

void k_puti(uint64_t n)
{
    char buf[24];
    uint8_t i = 23;
    buf[i] = 0;
    if (n == 0)
    {
        buf[--i] = '0';
    }
    else
    {
        while (n > 0)
        {
            buf[--i] = '0' + (n % 10);
            n = n / 10;
        }
    }
    k_puts(&buf[i]);
}

void k_puth(uint64_t n)
{
    static const char hex_chars[] = "0123456789abcdef";
    char buf[24];
    size_t i = sizeof(buf) - 1;
    buf[i] = 0;

    if (n == 0)
    {
        buf[--i] = '0';
    }
    else
    {
        while (n > 0)
        {
            buf[--i] = hex_chars[n & 0xfULL];
            n >>= 4;
        }
    }

    buf[--i] = 'x';
    buf[--i] = '0';
    k_puts(&buf[i]);
}

void tty_set_buffer_ptr(uintptr_t new_ptr){
    buffer = (struct Char*) (new_ptr + 0xB8000ULL);
}

#endif
