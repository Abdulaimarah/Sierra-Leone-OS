# Compilation Variables
CC = gcc
AS = nasm
LINKER = ld

CFLAGS = -m32 -ffreestanding -O2 -nostdlib -fno-builtin -fno-stack-protector -c
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T src/linker.ld

all: sleos.bin

sleos.bin: src/boot.o src/kernel.o
	$(LINKER) $(LDFLAGS) -o sleos.bin src/boot.o src/kernel.o

src/boot.o: src/boot.asm
	$(AS) $(ASFLAGS) src/boot.asm -o src/boot.o

src/kernel.o: src/kernel.c
	$(CC) $(CFLAGS) src/kernel.c -o src/kernel.o

run: sleos.bin
	qemu-system-i386 -kernel sleos.bin

clean:
	rm -f src/*.o sleos.bin// SLEOS - Sierra Leone Operating System Kernel Prototype
#define VIDEO_MEMORY (char*)0xB8000
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

int terminal_column = 0;
int terminal_row = 0;
char current_color = 0x0F; // White text on black background
char shell_buffer[256];
int buffer_index = 0;

// Forward Declarations
void print_string(const char* str);
void print_char(char c);
void execute_command(const char* cmd);

// Clear the screen and reset the terminal cursor pointers
void clear_screen() {
    char* video = VIDEO_MEMORY;
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT * 2; i += 2) {
        video[i] = ' ';
        video[i+1] = current_color;
    }
    terminal_column = 0;
    terminal_row = 0;
}

// Low-level string printer using Video VGA Text Memory mapping
void print_string(const char* str) {
    char* video = VIDEO_MEMORY;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            terminal_column = 0;
            terminal_row++;
            continue;
        }
        
        int index = (terminal_row * SCREEN_WIDTH + terminal_column) * 2;
        video[index] = str[i];
        video[index+1] = current_color;
        terminal_column++;
        
        if (terminal_column >= SCREEN_WIDTH) {
            terminal_column = 0;
            terminal_row++;
        }
    }
}

void print_char(char c) {
    char str[2] = {c, '\0'};
    print_string(str);
}

// Low-level port reading for keyboard input
unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

// A simple scancode-to-ascii mapper for local testing keyboard input
char get_ascii_char(unsigned char scancode) {
    switch(scancode) {
        case 0x1E: return 'a'; case 0x30: return 'b'; case 0x2E: return 'c';
        case 0x20: return 'd'; case 0x12: return 'e'; case 0x21: return 'f';
        case 0x22: return 'g'; case 0x23: return 'h'; case 0x17: return 'i';
        case 0x24: return 'j'; case 0x25: return 'k'; case 0x26: return 'l';
        case 0x32: return 'm'; case 0x31: return 'n'; case 0x18: return 'o';
        case 0x19: return 'p'; case 0x10: return 'q'; case 0x13: return 'r';
        case 0x1F: return 's'; case 0x14: return 't'; case 0x16: return 'u';
        case 0x2F: return 'v'; case 0x11: return 'w'; case 0x2D: return 'x';
        case 0x15: return 'y'; case 0x2C: return 'z'; case 0x39: return ' ';
        default: return 0;
    }
}

// Baseline Core Subsystem 1: Process Scheduler Simulator
void simulate_scheduler() {
    print_string("\n--- Starting SLEOS Hybrid Scheduler (FCFS + Round-Robin) ---\n");
    print_string("[INFO] Context switching initialized.\n");
    
    // Simulate FCFS Task
    print_string("[TASK 1] Executing Init Process (FCFS Scheduling mode)... Done.\n");
    
    // Simulate Round-Robin Context Switching Time Slices
    for (int quantum = 1; quantum <= 3; quantum++) {
        print_string("[SWITCH] Quantum Tick -> ");
        if (quantum % 2 == 1) {
            print_string("Context Swapped to [TASK 2: Local Network Service]\n");
        } else {
            print_string("Context Swapped to [TASK 3: UI Shell Main Loop]\n");
        }
    }
    print_string("[SUCCESS] All simulated threads yielded safely back to main loop.\n");
}

// Baseline Core Subsystem 2: Memory Manager Tracking Simulation
void simulate_memory_manager() {
    print_string("\n--- SLEOS Dynamic Memory Manager Map ---\n");
    print_string("Block 0x00100000 [KERNEL]  - Size: 512KB  | Status: LOCKED (SYS)\n");
    print_string("Block 0x00180000 [SCHED]   - Size: 1024KB | Status: ALLOCATED\n");
    print_string("Block 0x00280000 [SHELL]   - Size: 256KB  | Status: ALLOCATED\n");
    print_string("Block 0x002C0000 [FREE]    - Size: 4096KB | Status: AVAILABLE\n");
    print_string("\n[ACTION] Freeing Block 0x00180000...\n");
    print_string("Block 0x00180000 [SCHED]   - Status updated to: AVAILABLE (FREE)\n");
}

// A helper utility to safely compare command strings in a raw kernel environment
int strings_equal(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) return 0;
        i++;
    }
    return (s1[i] == s2[i]);
}

// Keyboard input driver and prompt handler loop
void handle_keyboard() {
    // Check if the keyboard status port has an active character ready
    if (inb(0x64) & 0x01) {
        unsigned char scancode = inb(0x60);
        
        // Handle Enter keypress
        if (scancode == 0x1C) {
            shell_buffer[buffer_index] = '\0';
            print_string("\n");
            if (buffer_index > 0) {
                execute_command(shell_buffer);
            }
            buffer_index = 0;
            print_string("\nsleos_shell> ");
        }
        // Handle basic character keys
        else if (!(scancode & 0x80)) {
            char ascii = get_ascii_char(scancode);
            if (ascii != 0 && buffer_index < 255) {
                shell_buffer[buffer_index++] = ascii;
                print_char(ascii);
            }
        }
    }
}

// Interactive Shell Command Processor
void execute_command(const char* cmd) {
    if (strings_equal(cmd, "help")) {
        print_string("Available Commands:\n");
        print_string("  help - Display system command manual\n");
        print_string("  ps   - Run FCFS / Round-Robin Process Scheduler Simulation\n");
        print_string("  mem  - View Memory Allocator Tables and tracking output\n");
        print_string("  clear- Wipe terminal view clean");
    } else if (strings_equal(cmd, "ps")) {
        simulate_scheduler();
    } else if (strings_equal(cmd, "mem")) {
        simulate_memory_manager();
    } else if (strings_equal(cmd, "clear")) {
        clear_screen();
    } else {
        print_string("Command not recognized. Type 'help' for directions.");
    }
}

// Your Main Entrypoint matching the Bootloader assignment call
void kernel_main() {
    clear_screen();
    
    // Mandatory local context heading required by Project Brief
    print_string("==================================================================\n");
    print_string("   Welcome to Sierra Leone OS (SLEOS) - Built by Limkokwing Students\n");
    print_string("     Addressing Low-Resource Computing and Digital Accessibility\n");
    print_string("==================================================================\n\n");
    
    print_string("Type 'help' to navigate available kernel subroutines.\n");
    print_string("\nsleos_shell> ");
    
    // Core OS Infinite Operational State Execution Loop
    while(1) {
        handle_keyboard();
        // Tiny structural delay loop to prevent emulator crashing
        for(volatile int i = 0; i < 5000; i++);
    }
}bits 32
global start
extern kernel_main

section .multiboot
    align 4
    dd 0x1BADB002            ; Magic number for Multiboot standard
    dd 0x00                  ; Flags
    dd - (0x1BADB002 + 0x00) ; Checksum to verify integrity

section .text
start:
    cli                      ; Clear interrupts
    mov esp, stack_space     ; Set up a stack pointer for C execution
    call kernel_main         ; Jump directly into your C kernel code
    hlt                      ; Halt the CPU if kernel execution ever stops

section .bss
resb 8192                    ; Allocate 8KB of memory space for the stack
stack_space:bits 32
global start
extern kernel_main

section .multiboot
    align 4
    dd 0x1BADB002            ; Magic number for Multiboot standard
    dd 0x00                  ; Flags
    dd - (0x1BADB002 + 0x00) ; Checksum to verify integrity

section .text
start:
    cli                      ; Clear interrupts
    mov esp, stack_space     ; Set up a stack pointer for C execution
    call kernel_main         ; Jump directly into your C kernel code
    hlt                      ; Halt the CPU if kernel execution ever stops

section .bss
resb 8192                    ; Allocate 8KB of memory space for the stack
stack_space:
