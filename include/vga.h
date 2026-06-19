#ifndef VGA_H
#define VGA_H

#include "types.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_ADDRESS 0xB8000

enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_WHITE = 15,
};

void vga_init(void);
void vga_putc(char c);
void vga_puts(const char* str);
void vga_clear(void);
void vga_set_color(uint8_t fore, uint8_t back);

#endif
