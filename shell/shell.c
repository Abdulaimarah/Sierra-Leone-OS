#include "shell.h"
#include "vga.h"
#include "keyboard.h"
#include "scheduler.h"
#include "memory.h"
#include "fs.h"

#define BUFFER_SIZE 64

// Primitive string utility implementations since string.h is unavailable
static int strlen(const char* str) {
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

static int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

static int strncmp(const char* s1, const char* s2, int n) {
    while (n--) {
        if (*s1 != *s2) return *(const unsigned char*)s1 - *(const unsigned char*)s2;
        if (*s1 == 0) return 0;
        s1++; s2++;
    }
    return 0;
}

void shell_init(void) {
    vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_puts("\n==================================================\n");
    vga_puts("     Welcome to Sierra Leone OS (SLeOS)       \n");
    vga_puts("  Built by Limkokwing Students | COMP 323 OS      \n");
    vga_puts("==================================================\n");
    vga_puts("Type 'help' to view available operations.\n\n");
}

static void print_prompt(void) {
    // Green colored prompt matching requirement: sleos@limkokwing:~$
    vga_set_color(10, VGA_COLOR_BLACK); // 10 = Light Green
    vga_puts("sleos@limkokwing");
    vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_puts(":~$ ");
}

void shell_loop(void) {
    char input_buffer[BUFFER_SIZE];
    int buffer_index = 0;

    print_prompt();

    while (1) {
        char c = keyboard_getc();

        if (c == 0) continue; // Ignore modifier scan keys (like Shift flags)

        if (c == '\n') {
            vga_putc('\n');
            input_buffer[buffer_index] = '\0'; // Null terminate string buffer

            // Process commands if input isn't completely empty
            if (buffer_index > 0) {
                
                // 1. HELP COMMAND
                if (strcmp(input_buffer, "help") == 0) {
                    vga_puts("\nAvailable Commands:\n");
                    vga_puts("  help       - Show this user helper information console matrix\n");
                    vga_puts("  ps         - View mock task parameters (FCFS model simulation)\n");
                    vga_puts("  sched-rr   - Run preemptive Round Robin context switches\n");
                    vga_puts("  mem        - Initialize and dump system allocation bitmaps\n");
                    vga_puts("  mem-demo   - Test dynamic First-Fit structural contiguous checks\n");
                    vga_puts("  ls         - List files stored in the in-memory flat disk\n");
                    vga_puts("  create     - Create an empty test file on storage\n");
                    vga_puts("  cat        - View raw data content within an existing file\n");
                
                // 2. SCHEDULER COMMANDS
                } else if (strcmp(input_buffer, "ps") == 0) {
                    run_fcfs_demo();
                } else if (strcmp(input_buffer, "sched-rr") == 0) {
                    run_rr_demo();
                
                // 3. MEMORY MANAGEMENT COMMANDS
                } else if (strcmp(input_buffer, "mem") == 0) {
                    memory_dump();
                } else if (strcmp(input_buffer, "mem-demo") == 0) {
                    vga_puts("\nAllocating 4 contiguous pages for Demo...\n");
                    int addr = memory_alloc(4);
                    memory_dump();
                    if(addr != -1) {
                        vga_puts("Freeing allocated pages...\n");
                        memory_free(addr, 4);
                        memory_dump();
                    }

                // 4. FILE SYSTEM COMMANDS
                } else if (strcmp(input_buffer, "ls") == 0) {
                    fs_ls();
                } else if (strncmp(input_buffer, "create ", 7) == 0) {
                    // Primitive command argument parsing offset extraction
                    char* filename = input_buffer + 7;
                    int res = fs_create(filename);
                    if (res >= 0) {
                        vga_puts("File created successfully. Writing sample payload data...\n");
                        fs_write(filename, "Hello from SLeOS! Built for Limkokwing compliance assessment.");
                    } else {
                        vga_puts("Error creating file (Already exists or disk capacity limit).\n");
                    }
                } else if (strncmp(input_buffer, "cat ", 4) == 0) {
                    char* filename = input_buffer + 4;
                    fs_cat(filename);

                // UNKNOWN COMMAND EXCEPTION
                } else {
                    vga_puts("Command unrecognized. Type 'help' for options.\n");
                }
            }

            // Reset loop conditions for next entry string sequence
            buffer_index = 0;
            print_prompt();

        } else if (c == '\b') { // Backspace character validation handler
            if (buffer_index > 0) {
                buffer_index--;
                vga_putc('\b'); // Visual wipe feedback inside VGA video track
            }
        } else {
            // Check boundaries to avoid cross-stack corruption exploits
            if (buffer_index < BUFFER_SIZE - 1) {
                input_buffer[buffer_index++] = c;
                vga_putc(c); // Mirror echo byte representation onto terminal panel
            }
        }
    }
}
