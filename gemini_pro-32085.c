//GEMINI-pro DATASET v1.0 Category: System administration ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of processes
#define MAX_PROCESSES 100

// Define the process structure
typedef struct process {
    int pid;            // Process ID
    int arrival_time;    // Arrival time
    int burst_time;     // Burst time
    int completion_time; // Completion time
    int turnaround_time; // Turnaround time
    int waiting_time;    // Waiting time
} process;

// Function to compare processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Function to calculate the average waiting time
double average_waiting_time(process *processes, int num_processes) {
    double total_waiting_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_waiting_time += processes[i].waiting_time;
    }
    return total_waiting_time / num_processes;
}

// Function to calculate the average turnaround time
double average_turnaround_time(process *processes, int num_processes) {
    double total_turnaround_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_turnaround_time += processes[i].turnaround_time;
    }
    return total_turnaround_time / num_processes;
}

// Function to print the process schedule
void print_schedule(process *processes, int num_processes) {
    printf("Process Schedule:\n");
    printf("--------------------------------------------------------------------\n");
    printf("| PID | Arrival Time | Burst Time | Completion Time | Turnaround Time | Waiting Time |\n");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < num_processes; i++) {
        printf("| %2d | %11d | %9d | %14d | %14d | %11d |\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time,
               processes[i].completion_time, processes[i].turnaround_time, processes[i].waiting_time);
    }
    printf("--------------------------------------------------------------------\n");
}

// Function to simulate the FCFS scheduling algorithm
void fcfs(process *processes, int num_processes) {
    // Sort the processes by arrival time
    qsort(processes, num_processes, sizeof(process), compare_arrival_time);

    // Initialize the current time to 0
    int current_time = 0;

    // Loop through the processes
    for (int i = 0; i < num_processes; i++) {
        // Calculate the completion time of the current process
        processes[i].completion_time = current_time + processes[i].burst_time;

        // Calculate the turnaround time of the current process
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;

        // Calculate the waiting time of the current process
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;

        // Update the current time
        current_time = processes[i].completion_time;
    }

    // Print the process schedule
    print_schedule(processes, num_processes);

    // Calculate the average waiting time
    double avg_waiting_time = average_waiting_time(processes, num_processes);

    // Calculate the average turnaround time
    double avg_turnaround_time = average_turnaround_time(processes, num_processes);

    // Print the average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

// Main function
int main() {
    // Initialize the processes
    process processes[] = {
        {1, 0, 5},
        {2, 3, 7},
        {3, 6, 4},
        {4, 9, 2},
        {5, 12, 3}
    };

    // Get the number of processes
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Simulate the FCFS scheduling algorithm
    fcfs(processes, num_processes);

    return 0;
}