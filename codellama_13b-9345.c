//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Linus Torvalds
/*
 * CPU Scheduling Algorithm Example Program
 *
 * This program demonstrates a simple CPU scheduling algorithm that
 * uses a round-robin approach to assign CPU time to processes.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 10
#define TIME_SLICE 1000 // 1 second time slice

typedef struct {
    int pid;
    int burst_time;
    int arrival_time;
    int priority;
} process_t;

int compare_processes(const void *a, const void *b) {
    process_t *process_a = (process_t *)a;
    process_t *process_b = (process_t *)b;

    return process_a->arrival_time - process_b->arrival_time;
}

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: burst time = %d, arrival time = %d, priority = %d\n",
               processes[i].pid, processes[i].burst_time, processes[i].arrival_time, processes[i].priority);
    }
}

int main() {
    process_t processes[MAX_PROCESSES] = {
        {1, 1000, 0, 1},
        {2, 500, 1000, 2},
        {3, 2000, 500, 3},
        {4, 300, 1500, 4},
        {5, 1000, 2000, 5},
        {6, 1500, 2500, 6},
        {7, 2500, 3000, 7},
        {8, 3500, 3500, 8},
        {9, 4000, 4000, 9},
        {10, 4500, 4500, 10},
    };

    int num_processes = sizeof(processes) / sizeof(process_t);

    qsort(processes, num_processes, sizeof(process_t), compare_processes);

    print_processes(processes, num_processes);

    int current_time = 0;
    int running_process = -1;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;

    while (running_process != -1) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time) {
                if (running_process == -1) {
                    running_process = i;
                    printf("Process %d starts running at time %d\n", processes[i].pid, current_time);
                } else {
                    if (processes[i].burst_time < processes[running_process].burst_time) {
                        printf("Process %d preempts process %d at time %d\n", processes[i].pid, processes[running_process].pid, current_time);
                        running_process = i;
                    }
                }
            }
        }

        if (running_process != -1) {
            processes[running_process].burst_time -= TIME_SLICE;
            current_time += TIME_SLICE;

            if (processes[running_process].burst_time == 0) {
                printf("Process %d finishes at time %d\n", processes[running_process].pid, current_time);
                running_process = -1;
            }
        }
    }

    for (int i = 0; i < num_processes; i++) {
        total_turnaround_time += current_time - processes[i].arrival_time;
        total_waiting_time += processes[i].burst_time - processes[i].priority;
    }

    printf("Average turnaround time = %d\n", total_turnaround_time / num_processes);
    printf("Average waiting time = %d\n", total_waiting_time / num_processes);

    return 0;
}