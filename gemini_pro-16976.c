//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a process
typedef struct Process {
    int pid;            // Process ID
    int arrival_time;    // Arrival time of the process
    int burst_time;     // Burst time of the process
    int remaining_time; // Remaining time of the process
    int priority;        // Priority of the process
} Process;

// Function to compare processes based on their arrival time
int compare_arrival_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Function to compare processes based on their remaining time
int compare_remaining_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->remaining_time - p2->remaining_time;
}

// Function to compare processes based on their priority
int compare_priority(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->priority - p2->priority;
}

// Function to perform FCFS (First Come First Serve) scheduling
void fcfs(Process *processes, int num_processes) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort the processes based on their arrival time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Iterate over the processes
    for (int i = 0; i < num_processes; i++) {
        // Calculate the waiting time for the current process
        int waiting_time = current_time - processes[i].arrival_time;

        // Calculate the turnaround time for the current process
        int turnaround_time = waiting_time + processes[i].burst_time;

        // Update the total waiting time and total turnaround time
        total_waiting_time += waiting_time;
        total_turnaround_time += turnaround_time;

        // Print the process information
        printf("Process %d: Waiting time = %d, Turnaround time = %d\n",
               processes[i].pid, waiting_time, turnaround_time);

        // Update the current time
        current_time += processes[i].burst_time;
    }

    // Calculate the average waiting time and average turnaround time
    float avg_waiting_time = (float)total_waiting_time / num_processes;
    float avg_turnaround_time = (float)total_turnaround_time / num_processes;

    // Print the average waiting time and average turnaround time
    printf("Average waiting time = %.2f\n", avg_waiting_time);
    printf("Average turnaround time = %.2f\n", avg_turnaround_time);
}

// Function to perform SJF (Shortest Job First) scheduling
void sjf(Process *processes, int num_processes) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort the processes based on their burst time
    qsort(processes, num_processes, sizeof(Process), compare_remaining_time);

    // Iterate over the processes
    for (int i = 0; i < num_processes; i++) {
        // Calculate the waiting time for the current process
        int waiting_time = current_time - processes[i].arrival_time;

        // Calculate the turnaround time for the current process
        int turnaround_time = waiting_time + processes[i].burst_time;

        // Update the total waiting time and total turnaround time
        total_waiting_time += waiting_time;
        total_turnaround_time += turnaround_time;

        // Print the process information
        printf("Process %d: Waiting time = %d, Turnaround time = %d\n",
               processes[i].pid, waiting_time, turnaround_time);

        // Update the current time
        current_time += processes[i].burst_time;
    }

    // Calculate the average waiting time and average turnaround time
    float avg_waiting_time = (float)total_waiting_time / num_processes;
    float avg_turnaround_time = (float)total_turnaround_time / num_processes;

    // Print the average waiting time and average turnaround time
    printf("Average waiting time = %.2f\n", avg_waiting_time);
    printf("Average turnaround time = %.2f\n", avg_turnaround_time);
}

// Function to perform priority scheduling
void priority(Process *processes, int num_processes) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort the processes based on their priority
    qsort(processes, num_processes, sizeof(Process), compare_priority);

    // Iterate over the processes
    for (int i = 0; i < num_processes; i++) {
        // Calculate the waiting time for the current process
        int waiting_time = current_time - processes[i].arrival_time;

        // Calculate the turnaround time for the current process
        int turnaround_time = waiting_time + processes[i].burst_time;

        // Update the total waiting time and total turnaround time
        total_waiting_time += waiting_time;
        total_turnaround_time += turnaround_time;

        // Print the process information
        printf("Process %d: Waiting time = %d, Turnaround time = %d\n",
               processes[i].pid, waiting_time, turnaround_time);

        // Update the current time
        current_time += processes[i].burst_time;
    }

    // Calculate the average waiting time and average turnaround time
    float avg_waiting_time = (float)total_waiting_time / num_processes;
    float avg_turnaround_time = (float)total_turnaround_time / num_processes;

    // Print the average waiting time and average turnaround time
    printf("Average waiting time = %.2f\n", avg_waiting_time);
    printf("Average turnaround time = %.2f\n", avg_turnaround_time);
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 2},
        {4, 6, 4},
        {5, 8, 1},
    };

    // Get the number of processes
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Print the header
    printf("CPU Scheduling Algorithms\n");

    // Perform FCFS scheduling
    printf("\nFCFS Scheduling\n");
    fcfs(processes, num_processes);

    // Perform SJF scheduling
    printf("\nSJF Scheduling\n");
    sjf(processes, num_processes);

    // Perform priority scheduling
    printf("\nPriority Scheduling\n");
    priority(processes, num_processes);

    return 0;
}