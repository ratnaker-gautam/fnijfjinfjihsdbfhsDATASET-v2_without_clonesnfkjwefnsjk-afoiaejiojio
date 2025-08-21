//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10

typedef struct Process {
    int process_id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void calculate_waiting_time(Process *processes) {
    int i = 0;
    processes[i].waiting_time = 0;
    for (i = 1; i < MAX_PROCESSES; i++) {
        processes[i].waiting_time = processes[i - 1].burst_time + processes[i - 1].waiting_time;
    }
}

void calculate_turnaround_time(Process *processes) {
    int i = 0;
    processes[i].turnaround_time = processes[i].burst_time + processes[i].waiting_time;
    for (i = 1; i < MAX_PROCESSES; i++) {
        processes[i].turnaround_time = processes[i].burst_time + processes[i].waiting_time;
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int i = 0;

    // Create processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].burst_time = rand() % 10;
    }

    // Calculate waiting time
    calculate_waiting_time(processes);

    // Calculate turnaround time
    calculate_turnaround_time(processes);

    // Print results
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}