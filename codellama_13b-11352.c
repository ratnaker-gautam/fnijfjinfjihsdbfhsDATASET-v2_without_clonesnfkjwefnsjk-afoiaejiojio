//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_NAME_LENGTH 20

// Process structure
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int arrival_time;
    int burst_time;
    int priority;
    int start_time;
    int finish_time;
    int turnaround_time;
    int waiting_time;
} Process;

// Function to calculate turnaround time and waiting time for a process
void calculate_time(Process *process) {
    process->turnaround_time = process->finish_time - process->arrival_time;
    process->waiting_time = process->turnaround_time - process->burst_time;
}

// Function to display the processes in the system
void display_processes(Process *processes, int num_processes) {
    printf("Processes in the system:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d. %s (%d, %d, %d)\n", processes[i].id, processes[i].name, processes[i].arrival_time, processes[i].burst_time, processes[i].priority);
    }
}

// Function to schedule the processes using the FCFS algorithm
void schedule_fcfs(Process *processes, int num_processes) {
    int current_time = 0;
    for (int i = 0; i < num_processes; i++) {
        processes[i].start_time = current_time;
        processes[i].finish_time = current_time + processes[i].burst_time;
        current_time = processes[i].finish_time;
        calculate_time(&processes[i]);
    }
    display_processes(processes, num_processes);
}

int main() {
    // Initialize processes
    Process processes[MAX_PROCESSES] = {
        {1, "Process 1", 0, 10, 3},
        {2, "Process 2", 1, 5, 5},
        {3, "Process 3", 2, 7, 1},
        {4, "Process 4", 3, 3, 2},
        {5, "Process 5", 4, 9, 4},
        {6, "Process 6", 5, 2, 6},
        {7, "Process 7", 6, 4, 7},
        {8, "Process 8", 7, 8, 3},
        {9, "Process 9", 8, 6, 1},
        {10, "Process 10", 9, 10, 5}
    };

    // Schedule processes using FCFS algorithm
    schedule_fcfs(processes, MAX_PROCESSES);

    return 0;
}