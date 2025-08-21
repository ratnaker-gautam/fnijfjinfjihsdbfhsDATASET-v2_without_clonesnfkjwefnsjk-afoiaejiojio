//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ultraprecise
/*
 * C CPU Scheduling Algorithms Example Program
 *
 * This program demonstrates a simple CPU scheduling algorithm called First-Come-First-Served (FCFS).
 *
 * The program takes as input a list of processes and their corresponding arrival times and
 * execution times, and outputs the order in which the processes are executed.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a process
typedef struct {
    int arrival_time; // Arrival time of the process
    int execution_time; // Execution time of the process
} Process;

// Function to sort processes by arrival time
int compare_processes(const void *a, const void *b) {
    Process *process_a = (Process *)a;
    Process *process_b = (Process *)b;
    return process_a->arrival_time - process_b->arrival_time;
}

// Function to execute a process
void execute_process(Process process) {
    printf("Executing process %d\n", process.arrival_time);
}

// Function to simulate the CPU scheduling algorithm
void cpu_scheduling(Process *processes, int num_processes) {
    // Sort the processes by arrival time
    qsort(processes, num_processes, sizeof(Process), compare_processes);

    // Execute the processes one by one
    for (int i = 0; i < num_processes; i++) {
        execute_process(processes[i]);
    }
}

int main() {
    // Define the processes
    Process processes[] = {
        {10, 20},
        {5, 10},
        {15, 5},
        {30, 15}
    };
    int num_processes = sizeof(processes) / sizeof(Process);

    // Simulate the CPU scheduling algorithm
    cpu_scheduling(processes, num_processes);

    return 0;
}