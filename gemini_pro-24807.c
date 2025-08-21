//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genious
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a process
typedef struct Process {
    int pid;        // Process ID
    int arrival_time; // Time when the process arrives in the ready queue
    int burst_time;  // Time required to execute the process
    int priority;    // Priority of the process
} Process;

// Function to compare two processes based on their arrival time
int compare_arrival_time(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;

    return p1->arrival_time - p2->arrival_time;
}

// Function to compare two processes based on their priority
int compare_priority(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;

    return p1->priority - p2->priority;
}

// Function to schedule processes using First-Come First-Served (FCFS) algorithm
void fcfs_scheduling(Process *processes, int num_processes) {
    // Sort the processes based on their arrival time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Initialize the current time to 0
    int current_time = 0;

    // Execute each process in the order of their arrival time
    for (int i = 0; i < num_processes; i++) {
        // Update the current time
        current_time += processes[i].burst_time;

        // Print the process details
        printf("Process %d executed from %d to %d\n", processes[i].pid, processes[i].arrival_time, current_time);
    }
}

// Function to schedule processes using Shortest Job First (SJF) algorithm
void sjf_scheduling(Process *processes, int num_processes) {
    // Sort the processes based on their burst time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Initialize the current time to 0
    int current_time = 0;

    // Execute each process in the order of their burst time
    for (int i = 0; i < num_processes; i++) {
        // Update the current time
        current_time += processes[i].burst_time;

        // Print the process details
        printf("Process %d executed from %d to %d\n", processes[i].pid, processes[i].arrival_time, current_time);
    }
}

// Function to schedule processes using Priority Scheduling algorithm
void priority_scheduling(Process *processes, int num_processes) {
    // Sort the processes based on their priority
    qsort(processes, num_processes, sizeof(Process), compare_priority);

    // Initialize the current time to 0
    int current_time = 0;

    // Execute each process in the order of their priority
    for (int i = 0; i < num_processes; i++) {
        // Update the current time
        current_time += processes[i].burst_time;

        // Print the process details
        printf("Process %d executed from %d to %d\n", processes[i].pid, processes[i].arrival_time, current_time);
    }
}

// Driver code
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5, 1},
        {2, 1, 3, 2},
        {3, 2, 4, 3},
        {4, 3, 2, 4},
        {5, 4, 1, 5},
    };

    // Get the number of processes
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Schedule the processes using FCFS algorithm
    printf("FCFS Scheduling:\n");
    fcfs_scheduling(processes, num_processes);

    // Schedule the processes using SJF algorithm
    printf("\nSJF Scheduling:\n");
    sjf_scheduling(processes, num_processes);

    // Schedule the processes using Priority Scheduling algorithm
    printf("\nPriority Scheduling:\n");
    priority_scheduling(processes, num_processes);

    return 0;
}