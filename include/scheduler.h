#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "types.h"

typedef struct {
    int id;
    const char* name;
    int burst_time;
    int remaining_time;
    int arrival_time;
    int waiting_time;
    int turnaround_time;
} Process;

void run_fcfs_demo(void);
void run_rr_demo(void);

#endif
