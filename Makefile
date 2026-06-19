# Toolchain flags targeting bare-metal 32-bit x86 environments
CC = i686-elf-gcc
ASM = nasm
LINK = i686-elf-ld

# Fallback to local host compilation flags if cross-compiler targets aren't globally mapped
ifeq (, $(shell which i686-elf-gcc))
    CC = gcc -m32 -fno-pie -fno-stack-protector -nostdlib
    LINK = ld -m elf_i386
endif

CFLAGS = -Iinclude -ffreestanding -O2 -Wall -Wextra

# Source targets grouping matrices
OBJ = boot/boot.o \
      kernel/kernel.o \
      kernel/scheduler.o \
      kernel/memory.o \
      drivers/vga.o \
      drivers/keyboard.o \
      fs/fs.o \
      shell/shell.o

all: sleos.elf

# Pattern rule for matching generic C files compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Rule for building the assembly bootloader section
boot/boot.o: boot/boot.asm
	$(ASM) -f elf32 boot/boot.asm -o boot/boot.o

# Merge compilation artifacts into the bootable kernel
sleos.elf: $(OBJ)
	$(LINK) -T linker.ld -o sleos.elf $(OBJ)

# Launch the operating system prototype within the virtual emulator
run: sleos.elf
	qemu-system-i386 -kernel sleos.elf

# Clear out intermediate object binaries
clean:
	rm -f $(OBJ) sleos.elf
