//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 5

struct process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void calculate_waiting_time(struct process *process) {
    process->waiting_time = process->arrival_time - process->burst_time;
}

void calculate_turnaround_time(struct process *process) {
    process->turnaround_time = process->waiting_time + process->burst_time;
}

int main() {
    struct process processes[MAX_PROCESSES];

    // Create processes
    processes[0] = (struct process) {
        .process_id = 0,
        .arrival_time = 0,
        .burst_time = 5,
    };

    processes[1] = (struct process) {
        .process_id = 1,
        .arrival_time = 2,
        .burst_time = 4,
    };

    processes[2] = (struct process) {
        .process_id = 2,
        .arrival_time = 3,
        .burst_time = 6,
    };

    processes[3] = (struct process) {
        .process_id = 3,
        .arrival_time = 4,
        .burst_time = 3,
    };

    processes[4] = (struct process) {
        .process_id = 4,
        .arrival_time = 5,
        .burst_time = 2,
    };

    // Calculate waiting time and turnaround time
    for (int i = 0; i < MAX_PROCESSES; i++) {
        calculate_waiting_time(&processes[i]);
        calculate_turnaround_time(&processes[i]);
    }

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}