//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Node structure for a process
typedef struct Process {
    int pid;            // Process ID
    int arrival_time;    // Arrival time
    int burst_time;     // Burst time
    int remaining_time; // Remaining time
} Process;

// Comparison function for sorting processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Comparison function for sorting processes by remaining time
int compare_remaining_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->remaining_time - p2->remaining_time;
}

// Function to execute First-Come First-Served (FCFS) scheduling
void fcfs(Process *processes, int num_processes) {
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes by arrival time
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    // Execute processes in order of arrival
    for (int i = 0; i < num_processes; i++) {
        Process *process = &processes[i];

        // Calculate waiting time and turnaround time
        process->remaining_time -= 1;
        total_waiting_time += process->remaining_time;
        total_turnaround_time += process->burst_time;
    }

    // Calculate average waiting time and average turnaround time
    float avg_waiting_time = (float)total_waiting_time / num_processes;
    float avg_turnaround_time = (float)total_turnaround_time / num_processes;

    // Print results
    printf("\nFCFS Scheduling\n");
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

// Function to execute Shortest Job First (SJF) scheduling
void sjf(Process *processes, int num_processes) {
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes by burst time
    qsort(processes, num_processes, sizeof(Process), compare_remaining_time);

    // Execute processes in order of burst time
    for (int i = 0; i < num_processes; i++) {
        Process *process = &processes[i];

        // Calculate waiting time and turnaround time
        process->remaining_time -= 1;
        total_waiting_time += process->remaining_time;
        total_turnaround_time += process->burst_time;
    }

    // Calculate average waiting time and average turnaround time
    float avg_waiting_time = (float)total_waiting_time / num_processes;
    float avg_turnaround_time = (float)total_turnaround_time / num_processes;

    // Print results
    printf("\nSJF Scheduling\n");
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

// Function to execute Round Robin (RR) scheduling
void rr(Process *processes, int num_processes, int quantum) {
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Initialize the queue
    int queue[num_processes];
    int head = 0;
    int tail = 0;

    // Initialize the remaining time for each process
    for (int i = 0; i < num_processes; i++) {
        processes[i].remaining_time = processes[i].burst_time;
    }

    int time = 0;
    while (head != tail) {
        // Get the next process from the queue
        Process *process = &processes[queue[head]];

        // Increment the time
        time++;

        // Execute the process for one time unit
        process->remaining_time -= 1;

        // If the process has finished, remove it from the queue
        if (process->remaining_time == 0) {
            total_turnaround_time += time - process->arrival_time;
            head = (head + 1) % num_processes;
        }

        // If the process has not finished, add it to the end of the queue
        else {
            tail = (tail + 1) % num_processes;
            queue[tail] = process->pid;
        }
    }

    // Calculate average waiting time and average turnaround time
    float avg_waiting_time = (float)total_waiting_time / num_processes;
    float avg_turnaround_time = (float)total_turnaround_time / num_processes;

    // Print results
    printf("\nRR Scheduling\n");
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

int main() {
    // Create a set of processes
    Process processes[] = {
        {1, 0, 5},
        {2, 1, 7},
        {3, 4, 3},
        {4, 7, 2},
        {5, 10, 4}
    };
    int num_processes = sizeof(processes) / sizeof(Process);

    // Execute FCFS scheduling
    fcfs(processes, num_processes);

    // Execute SJF scheduling
    sjf(processes, num_processes);

    // Execute RR scheduling with quantum 2
    rr(processes, num_processes, 2);

    return 0;
}