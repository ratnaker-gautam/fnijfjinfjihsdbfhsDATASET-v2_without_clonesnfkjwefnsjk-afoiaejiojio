//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// CPU Scheduling Algorithms Example Program

// Definition of the process structure
typedef struct {
    int pid;
    int burst_time;
    int arrival_time;
    int turnaround_time;
    int waiting_time;
    int completion_time;
} process;

// Function to calculate the turnaround time
int calculate_turnaround_time(process p, int start_time) {
    return p.burst_time + start_time - p.arrival_time;
}

// Function to calculate the waiting time
int calculate_waiting_time(process p, int start_time) {
    return calculate_turnaround_time(p, start_time) - p.burst_time;
}

// Function to calculate the completion time
int calculate_completion_time(process p, int start_time) {
    return start_time + p.burst_time;
}

// Function to print the results
void print_results(process p, int start_time) {
    printf("Process ID: %d\n", p.pid);
    printf("Arrival Time: %d\n", p.arrival_time);
    printf("Burst Time: %d\n", p.burst_time);
    printf("Turnaround Time: %d\n", calculate_turnaround_time(p, start_time));
    printf("Waiting Time: %d\n", calculate_waiting_time(p, start_time));
    printf("Completion Time: %d\n", calculate_completion_time(p, start_time));
}

int main() {
    // Create an array of processes
    process processes[] = {
        {1, 2, 0, 0, 0, 0},
        {2, 3, 2, 0, 0, 0},
        {3, 1, 4, 0, 0, 0},
        {4, 2, 6, 0, 0, 0},
        {5, 3, 8, 0, 0, 0},
    };

    // Calculate the turnaround time, waiting time, and completion time for each process
    for (int i = 0; i < 5; i++) {
        processes[i].turnaround_time = calculate_turnaround_time(processes[i], processes[i].arrival_time);
        processes[i].waiting_time = calculate_waiting_time(processes[i], processes[i].arrival_time);
        processes[i].completion_time = calculate_completion_time(processes[i], processes[i].arrival_time);
    }

    // Print the results
    for (int i = 0; i < 5; i++) {
        print_results(processes[i], processes[i].arrival_time);
    }

    return 0;
}