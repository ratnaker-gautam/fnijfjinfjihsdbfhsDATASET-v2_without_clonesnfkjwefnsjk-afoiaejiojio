//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#define NUM_PROCESSES 4
#define TIME_SLICE_MS 1000

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int cpu_time;
    int remaining_time;
} process_t;

void round_robin_scheduling(process_t *processes, int num_processes) {
    int current_time = 0;
    int current_process = 0;
    int next_process = 0;

    while (current_time < 1000) {
        if (current_process < num_processes) {
            printf("Process %d executing at time %d\n", processes[current_process].pid, current_time);
            current_process++;
        } else {
            current_process = 0;
            next_process = (current_process + 1) % num_processes;
            printf("Process %d is waiting at time %d\n", processes[next_process].pid, current_time);
            current_time += processes[next_process].burst_time;
            processes[next_process].waiting_time += current_time - processes[next_process].arrival_time;
            processes[next_process].cpu_time += current_time - processes[next_process].arrival_time;
            printf("Process %d is executing at time %d\n", processes[next_process].pid, current_time);
            current_time += TIME_SLICE_MS;
        }
    }
}

int main() {
    process_t processes[NUM_PROCESSES];
    int i;

    for (i = 0; i < NUM_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = rand() % 1000;
        processes[i].burst_time = rand() % 1000;
        processes[i].waiting_time = 0;
        processes[i].cpu_time = 0;
        processes[i].remaining_time = processes[i].burst_time;
    }

    round_robin_scheduling(processes, NUM_PROCESSES);

    for (i = 0; i < NUM_PROCESSES; i++) {
        printf("Process %d: Waiting time = %d ms, CPU time = %d ms\n", processes[i].pid, processes[i].waiting_time, processes[i].cpu_time);
    }

    return 0;
}