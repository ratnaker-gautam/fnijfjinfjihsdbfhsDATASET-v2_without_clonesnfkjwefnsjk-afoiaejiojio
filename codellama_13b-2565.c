//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: immersive
// CPU Scheduling Algorithm: First-Come-First-Served (FCFS)

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PROCESSES 5
#define MAX_BURST_TIME 10
#define MAX_ARRIVAL_TIME 5

// Process structure
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
} Process;

// Function to calculate turnaround time and waiting time
void calculate_turnaround_waiting_time(Process *processes, int n) {
    for (int i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].burst_time + processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    }
}

// Function to print the results
void print_results(Process *processes, int n) {
    printf("Processes | Arrival Time | Burst Time | Turnaround Time | Waiting Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d | %d | %d | %d | %d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].turnaround_time, processes[i].waiting_time);
    }
}

int main() {
    srand(time(0));

    Process processes[NUM_PROCESSES];

    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = rand() % MAX_ARRIVAL_TIME;
        processes[i].burst_time = rand() % MAX_BURST_TIME;
    }

    calculate_turnaround_waiting_time(processes, NUM_PROCESSES);
    print_results(processes, NUM_PROCESSES);

    return 0;
}