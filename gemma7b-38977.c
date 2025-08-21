//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME_SLICE 10

// Define a structure to represent a process
typedef struct process {
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} process;

// Function to compare processes
int compare(process a, process b) {
    return a.arrival_time - b.arrival_time;
}

// Function to calculate waiting time
void calculate_waiting_time(process *p) {
    p->waiting_time = p->arrival_time - p->execution_time;
}

// Function to calculate turnaround time
void calculate_turnaround_time(process *p) {
    p->turnaround_time = p->execution_time + p->waiting_time;
}

// Main function
int main() {
    // Create an array of processes
    process processes[MAX_PROCESSES];

    // Initialize the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_TIME_SLICE;
        processes[i].execution_time = rand() % MAX_TIME_SLICE;
    }

    // Sort the processes by arrival time
    qsort(processes, MAX_PROCESSES, sizeof(process), compare);

    // Calculate the waiting time and turnaround time for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        calculate_waiting_time(&processes[i]);
        calculate_turnaround_time(&processes[i]);
    }

    // Print the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Arrival Time: %d, Execution Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}