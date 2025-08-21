//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Struct for Process
struct Process {
    int pid;
    int burst_time;
    int arrival_time;
    int turnaround_time;
    int waiting_time;
};

// Function to print Process details
void print_process(struct Process p) {
    printf("Process %d:\n", p.pid);
    printf("Burst Time: %d\n", p.burst_time);
    printf("Arrival Time: %d\n", p.arrival_time);
    printf("Turnaround Time: %d\n", p.turnaround_time);
    printf("Waiting Time: %d\n", p.waiting_time);
}

// Function to sort Processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
    struct Process *p1 = (struct Process *)a;
    struct Process *p2 = (struct Process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Function to sort Processes by burst time
int compare_burst_time(const void *a, const void *b) {
    struct Process *p1 = (struct Process *)a;
    struct Process *p2 = (struct Process *)b;
    return p1->burst_time - p2->burst_time;
}

// Function to calculate waiting time and turnaround time for a Process
void calculate_waiting_and_turnaround_time(struct Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        int waiting_time = 0;
        int turnaround_time = processes[i].burst_time;
        for (int j = 0; j < i; j++) {
            waiting_time += processes[j].burst_time;
        }
        processes[i].waiting_time = waiting_time;
        processes[i].turnaround_time = turnaround_time + waiting_time;
    }
}

// Function to calculate average waiting and turnaround time for a set of Processes
void calculate_average_waiting_and_turnaround_time(struct Process *processes, int num_processes) {
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    float average_waiting_time = (float)total_waiting_time / num_processes;
    float average_turnaround_time = (float)total_turnaround_time / num_processes;
    printf("Average Waiting Time: %.2f\n", average_waiting_time);
    printf("Average Turnaround Time: %.2f\n", average_turnaround_time);
}

// Main function
int main() {
    struct Process processes[] = {
        {1, 3, 0, 0, 0},
        {2, 6, 1, 0, 0},
        {3, 2, 2, 0, 0},
        {4, 4, 3, 0, 0},
        {5, 5, 4, 0, 0}
    };
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Sort Processes by arrival time
    qsort(processes, num_processes, sizeof(struct Process), compare_arrival_time);

    // Sort Processes by burst time
    qsort(processes, num_processes, sizeof(struct Process), compare_burst_time);

    // Calculate waiting and turnaround time for each Process
    calculate_waiting_and_turnaround_time(processes, num_processes);

    // Print Process details
    for (int i = 0; i < num_processes; i++) {
        print_process(processes[i]);
    }

    // Calculate average waiting and turnaround time
    calculate_average_waiting_and_turnaround_time(processes, num_processes);

    return 0;
}