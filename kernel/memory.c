#include "memory.h"
#include "vga.h"

static uint8_t memory_bitmap[TOTAL_PAGES];

void memory_init(void) {
    for (int i = 0; i < TOTAL_PAGES; i++) {
        memory_bitmap[i] = 0;
    }
}

int memory_alloc(int num_pages) {
    int contiguous_count = 0;
    int start_index = -1;
    for (int i = 0; i < TOTAL_PAGES; i++) {
        if (memory_bitmap[i] == 0) {
            if (contiguous_count == 0) start_index = i;
            contiguous_count++;
            if (contiguous_count == num_pages) {
                for (int j = start_index; j < start_index + num_pages; j++) {
                    memory_bitmap[j] = 1;
                }
                return start_index;
            }
        } else {
            contiguous_count = 0;
        }
    }
    return -1;
}

void memory_free(int start_page, int num_pages) {
    for (int i = start_page; i < start_page + num_pages; i++) {
        if (i < TOTAL_PAGES) memory_bitmap[i] = 0;
    }
}

void memory_dump(void) {
    vga_puts("\nSLeOS Memory Bitmap Layout:\n");
    for (int i = 0; i < TOTAL_PAGES; i++) {
        if (i > 0 && i % 16 == 0) vga_putc('\n');
        vga_putc(memory_bitmap[i] == 1 ? '#' : '.');
    }
    vga_puts("\n");
}
