//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define SHOCKINGLY_SHORT_TIME_SLICE 10

typedef struct {
    int arrival_time;
    int burst_time;
    int remaining_time;
    int turnaround_time;
    int waiting_time;
    int executed;
} Process;

typedef struct {
    int total_processes;
    Process *processes;
} ProcessSet;

void print_process_set(ProcessSet *process_set) {
    printf("===========================================\n");
    printf("**SHOCKINGLY DETAILED PROCESS SCHEDULING**\n");
    printf("===========================================\n");
    printf("Total Processes: %d\n", process_set->total_processes);
    printf("%-5s %-10s %-10s %-10s %-10s %-10s %-5s\n", "PID", "Arrival Time", "Burst Time", "Remaining Time", "Turnaround Time", "Waiting Time", "Executed");
    for (int i = 0; i < process_set->total_processes; i++) {
        printf("%-5d %-10d %-10d %-10d %-10d %-10d %-5d\n",
               process_set->processes[i].arrival_time,
               process_set->processes[i].burst_time,
               process_set->processes[i].remaining_time,
               process_set->processes[i].turnaround_time,
               process_set->processes[i].waiting_time,
               process_set->processes[i].executed);
    }
    printf("===========================================\n");
}

void swap_processes(Process *a, Process *b) {
    Process temp = *a;
    *a = *b;
    *b = temp;
}

void sort_processes(ProcessSet *process_set) {
    for (int i = 0; i < process_set->total_processes; i++) {
        for (int j = 0; j < process_set->total_processes - 1 - i; j++) {
            if (process_set->processes[j].arrival_time > process_set->processes[j + 1].arrival_time) {
                swap_processes(&process_set->processes[j], &process_set->processes[j + 1]);
            }
        }
    }
}

void round_robin_schedule(ProcessSet *process_set) {
    int current_time = 0;
    int processes_completed = 0;

    while (processes_completed < process_set->total_processes) {
        for (int i = 0; i < process_set->total_processes; i++) {
            if (process_set->processes[i].arrival_time <= current_time && process_set->processes[i].remaining_time > 0) {
                if (process_set->processes[i].remaining_time > SHOCKINGLY_SHORT_TIME_SLICE) {
                    process_set->processes[i].remaining_time -= SHOCKINGLY_SHORT_TIME_SLICE;
                    current_time += SHOCKINGLY_SHORT_TIME_SLICE;
                } else {
                    process_set->processes[i].remaining_time = 0;
                    process_set->processes[i].turnaround_time = current_time - process_set->processes[i].arrival_time;
                    process_set->processes[i].waiting_time = process_set->processes[i].turnaround_time - process_set->processes[i].burst_time;
                    process_set->processes[i].executed = 1;
                    processes_completed++;
                }
            }
        }
    }
}

int main() {
    ProcessSet process_set = {
        .total_processes = 5,
        .processes = (Process[]) {
            {0, 10, 10, 0, 0, 0},
            {3, 5, 5, 0, 0, 0},
            {5, 2, 2, 0, 0, 0},
            {8, 4, 4, 0, 0, 0},
            {10, 12, 12, 0, 0, 0},
        }
    };

    sort_processes(&process_set);

    printf("**BEFORE SCHEDULING**\n");
    print_process_set(&process_set);

    round_robin_schedule(&process_set);

    printf("**AFTER SCHEDULING**\n");
    print_process_set(&process_set);

    return 0;
}