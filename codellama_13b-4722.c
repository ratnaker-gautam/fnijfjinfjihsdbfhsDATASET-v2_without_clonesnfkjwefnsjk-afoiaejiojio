//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// CPU Scheduling Algorithm

// Process Structure
typedef struct {
    int pid;
    int burst_time;
    int arrival_time;
    int turnaround_time;
    int waiting_time;
    int priority;
} Process;

// Function to calculate turnaround time
int calculate_turnaround_time(Process process, int start_time) {
    return process.burst_time + start_time - process.arrival_time;
}

// Function to calculate waiting time
int calculate_waiting_time(Process process, int start_time) {
    return process.turnaround_time - process.burst_time;
}

// Function to sort processes by priority
int compare_processes(const void *a, const void *b) {
    Process *process1 = (Process *)a;
    Process *process2 = (Process *)b;
    return process1->priority - process2->priority;
}

// Function to sort processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
    Process *process1 = (Process *)a;
    Process *process2 = (Process *)b;
    return process1->arrival_time - process2->arrival_time;
}

// Function to execute a process
void execute_process(Process process) {
    printf("Executing process %d with burst time %d and priority %d\n", process.pid, process.burst_time, process.priority);
    process.turnaround_time = calculate_turnaround_time(process, 0);
    process.waiting_time = calculate_waiting_time(process, 0);
}

int main() {
    // Initialize process array
    Process processes[] = {
        {1, 5, 0, 0, 0, 3},
        {2, 3, 1, 0, 0, 2},
        {3, 4, 2, 0, 0, 1},
        {4, 2, 3, 0, 0, 4},
        {5, 1, 4, 0, 0, 5}
    };

    // Sort processes by arrival time
    qsort(processes, sizeof(processes) / sizeof(Process), sizeof(Process), compare_arrival_time);

    // Sort processes by priority
    qsort(processes, sizeof(processes) / sizeof(Process), sizeof(Process), compare_processes);

    // Execute processes
    for (int i = 0; i < sizeof(processes) / sizeof(Process); i++) {
        execute_process(processes[i]);
    }

    return 0;
}