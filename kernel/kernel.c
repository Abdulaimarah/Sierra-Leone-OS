#include "vga.h"
#include "keyboard.h"
#include "memory.h"
#include "fs.h"
#include "shell.h"

void kernel_main(void) {
    // 1. Reset visual display and set up terminal colors
    vga_clear();
    
    // 2. Initialize subsystems
    memory_init();
    fs_init();
    
    // 3. Launch UI environment greeting console message
    shell_init();
    
    // 4. Enter the persistent command listener loop
    shell_loop();
}
