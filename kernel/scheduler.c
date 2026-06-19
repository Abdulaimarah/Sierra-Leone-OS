#include "scheduler.h"
#include "vga.h"

static void print_int(int num) {
    if (num == 0) { vga_putc('0'); return; }
    char buf[12]; int i = 10; buf[11] = '\0';
    while (num > 0) { buf[--i] = (num % 10) + '0'; num /= 10; }
    vga_puts(&buf[i]);
}

void run_fcfs_demo(void) {
    Process proc[3] = {
        {1, "Task_Alpha", 6, 6, 0, 0, 0},
        {2, "Task_Beta",  3, 3, 0, 0, 0},
        {3, "Task_Gamma", 4, 4, 0, 0, 0}
    };
    vga_puts("\n--- Running FCFS Scheduler ---\n");
    int current_time = 0;
    for (int i = 0; i < 3; i++) {
        vga_puts("Running: "); vga_puts(proc[i].name);
        vga_puts(" | Burst: "); print_int(proc[i].burst_time); vga_puts("\n");
        proc[i].waiting_time = current_time;
        current_time += proc[i].burst_time;
        proc[i].turnaround_time = current_time;
    }
}

void run_rr_demo(void) {
    Process proc[3] = {
        {1, "Task1", 5, 5, 0, 0, 0},
        {2, "Task2", 2, 2, 0, 0, 0},
        {3, "Task3", 4, 4, 0, 0, 0}
    };
    int quantum = 3;
    int current_time = 0;
    int done;
    vga_puts("\n--- Running Round Robin (Q=3) ---\n");
    do {
        done = 1;
        for (int i = 0; i < 3; i++) {
            if (proc[i].remaining_time > 0) {
                done = 0;
                vga_puts("[Switch] -> "); vga_puts(proc[i].name);
                if (proc[i].remaining_time > quantum) {
                    current_time += quantum;
                    proc[i].remaining_time -= quantum;
                    vga_puts(" (Yielding)\n");
                } else {
                    current_time += proc[i].remaining_time;
                    proc[i].remaining_time = 0;
                    vga_puts(" (Done)\n");
                }
            }
        }
    } while (!done);
}
