#include "fs.h"
#include "vga.h"

static File file_system_table[MAX_FILES];

static int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

static void strcpy(char* dest, const char* src) {
    while ((*dest++ = *src++));
}

void fs_init(void) {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system_table[i].is_used = 0;
    }
}

int fs_create(const char* name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system_table[i].is_used && strcmp(file_system_table[i].name, name) == 0) {
            return -1; // File already exists
        }
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system_table[i].is_used) {
            strcpy(file_system_table[i].name, name);
            file_system_table[i].size = 0;
            file_system_table[i].is_used = 1;
            return i;
        }
    }
    return -2; // Disk full
}

int fs_write(const char* name, const char* text) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system_table[i].is_used && strcmp(file_system_table[i].name, name) == 0) {
            int len = 0;
            while (text[len] != '\0' && len < MAX_FILE_SIZE - 1) {
                file_system_table[i].data[len] = text[len];
                len++;
            }
            file_system_table[i].data[len] = '\0';
            file_system_table[i].size = len;
            return 0;
        }
    }
    return -1; // File not found
}

void fs_ls(void) {
    vga_puts("\nListing files stored in flat disk:\n");
    int count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system_table[i].is_used) {
            vga_puts(" -> "); vga_puts(file_system_table[i].name);
            vga_puts("\n");
            count++;
        }
    }
    if (count == 0) {
        vga_puts(" (No files found. Use 'create <filename>' to make one!)\n");
    }
}

void fs_cat(const char* name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system_table[i].is_used && strcmp(file_system_table[i].name, name) == 0) {
            vga_puts("\n"); vga_puts(file_system_table[i].data); vga_puts("\n");
            return;
        }
    }
    vga_puts("\nError: File target not located.\n");
}
