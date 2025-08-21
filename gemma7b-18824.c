//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROC 5

// Define a structure to represent a process
typedef struct process {
    int pid;
    int arrival_time;
    int service_time;
    int completion_time;
} process;

// Function to compare processes
int compare(process *a, process *b) {
    return a->arrival_time - b->arrival_time;
}

// Function to calculate completion time
void calculate_completion_time(process *p) {
    p->completion_time = p->arrival_time + p->service_time;
}

// Function to simulate CPU scheduling
void simulate_cpu_scheduling(process *processes) {
    // Sort processes based on arrival time
    qsort(processes, MAX_PROC, sizeof(process), compare);

    // Calculate completion time for each process
    for (int i = 0; i < MAX_PROC; i++) {
        calculate_completion_time(&processes[i]);
    }

    // Print completion time for each process
    for (int i = 0; i < MAX_PROC; i++) {
        printf("Process %d completed at time %d\n", processes[i].pid, processes[i].completion_time);
    }
}

int main() {
    // Create an array of processes
    process processes[MAX_PROC];

    // Initialize processes
    processes[0].pid = 1;
    processes[0].arrival_time = 0;
    processes[0].service_time = 5;

    processes[1].pid = 2;
    processes[1].arrival_time = 2;
    processes[1].service_time = 3;

    processes[2].pid = 3;
    processes[2].arrival_time = 4;
    processes[2].service_time = 4;

    processes[3].pid = 4;
    processes[3].arrival_time = 6;
    processes[3].service_time = 2;

    processes[4].pid = 5;
    processes[4].arrival_time = 8;
    processes[4].service_time = 3;

    // Simulate CPU scheduling
    simulate_cpu_scheduling(processes);

    return 0;
}