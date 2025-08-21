//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
// C program to demonstrate CPU Scheduling Algorithms
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a process
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
} process_t;

// Function to calculate turnaround time
void calculate_turnaround_time(process_t *process, int n) {
    for (int i = 0; i < n; i++) {
        process[i].turnaround_time = process[i].burst_time + process[i].arrival_time;
    }
}

// Function to calculate waiting time
void calculate_waiting_time(process_t *process, int n) {
    for (int i = 0; i < n; i++) {
        process[i].waiting_time = process[i].turnaround_time - process[i].burst_time;
    }
}

// Function to calculate response time
void calculate_response_time(process_t *process, int n) {
    for (int i = 0; i < n; i++) {
        process[i].response_time = process[i].arrival_time;
    }
}

// Function to display the CPU scheduling algorithm
void display_cpu_scheduling_algorithm(process_t *process, int n) {
    printf("CPU Scheduling Algorithm\n");
    printf("PID\tArrival Time\tBurst Time\tTurnaround Time\tWaiting Time\tResponse Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", process[i].pid, process[i].arrival_time, process[i].burst_time, process[i].turnaround_time, process[i].waiting_time, process[i].response_time);
    }
}

int main() {
    // Initialize the processes
    process_t process[3];
    process[0].pid = 1;
    process[0].arrival_time = 0;
    process[0].burst_time = 10;
    process[1].pid = 2;
    process[1].arrival_time = 2;
    process[1].burst_time = 5;
    process[2].pid = 3;
    process[2].arrival_time = 4;
    process[2].burst_time = 8;

    // Calculate the turnaround time, waiting time, and response time
    calculate_turnaround_time(process, 3);
    calculate_waiting_time(process, 3);
    calculate_response_time(process, 3);

    // Display the CPU scheduling algorithm
    display_cpu_scheduling_algorithm(process, 3);

    return 0;
}