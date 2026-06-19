# SLeOS — Sierra Leone OS
## A Minimal Bootable Operating System Prototype
### Limkokwing University of Creative Technology, Sierra Leone
**COMP 323 – Operating Systems | Group Project**

---

## 📋 Project Overview
SLeOS is a custom x86 operating system kernel built from scratch in C and Assembly, emulated via QEMU. It implements fundamental OS components to demonstrate low-resource computing solutions.

---

## 🏗️ Project Components
* **Bootloader (`boot.asm`)**: Multiboot-compliant x86 assembly entry.
* **VGA Driver (`vga.c`)**: Direct text manipulation at address `0xB8000` with scrolling.
* **Keyboard Driver (`keyboard.c`)**: Polling-based PS/2 input with US QWERTY mapping.
* **Scheduler (`scheduler.c`)**: Simulates FCFS and Round Robin (Quantum = 3) scheduling.
* **Memory Manager (`memory.c`)**: 256 KB RAM allocation tracking using a 64-frame bitmap.
* **File System (`fs.c`)**: Flat in-memory storage array supporting up to 16 files.
* **Shell (`shell.c`)**: Interactive command line prompt (`sleos@limkokwing:~$`).

---

## ⚙️ How to Build and Run
To clear intermediate files, compile the kernel, and launch the emulation environment via QEMU, run:

```bash
make clean
make all
make run
