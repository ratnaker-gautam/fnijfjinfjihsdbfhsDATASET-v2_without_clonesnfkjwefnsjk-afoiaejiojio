//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority
    int remaining;  // Remaining burst time
} Process;

// Function to compare processes by arrival time
int compareArrival(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    return p1->arrival - p2->arrival;
}

// Function to compare processes by priority
int comparePriority(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    return p2->priority - p1->priority;
}

// Function to schedule processes using First-Come First-Served (FCFS) algorithm
void fcfs(Process processes[], int n) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrival);

    // Calculate waiting and turnaround times
    for (int i = 0; i < n; i++) {
        processes[i].remaining = processes[i].burst;
        if (current_time < processes[i].arrival) {
            current_time = processes[i].arrival;
        }
        while (processes[i].remaining > 0) {
            current_time++;
            processes[i].remaining--;
        }
        total_waiting_time += current_time - processes[i].arrival - processes[i].burst;
        total_turnaround_time += current_time - processes[i].arrival;
    }

    // Print results
    printf("FCFS Scheduling:\n");
    printf("Average Waiting Time: %.2f\n", (double)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_turnaround_time / n);
}

// Function to schedule processes using Shortest Job First (SJF) algorithm
void sjf(Process processes[], int n) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes by burst time
    qsort(processes, n, sizeof(Process), compareArrival);

    // Calculate waiting and turnaround times
    for (int i = 0; i < n; i++) {
        processes[i].remaining = processes[i].burst;
        if (current_time < processes[i].arrival) {
            current_time = processes[i].arrival;
        }
        while (processes[i].remaining > 0) {
            current_time++;
            processes[i].remaining--;
            for (int j = i + 1; j < n; j++) {
                if (processes[j].remaining > 0 && processes[j].burst < processes[i].remaining) {
                    Process temp = processes[i];
                    processes[i] = processes[j];
                    processes[j] = temp;
                }
            }
        }
        total_waiting_time += current_time - processes[i].arrival - processes[i].burst;
        total_turnaround_time += current_time - processes[i].arrival;
    }

    // Print results
    printf("SJF Scheduling:\n");
    printf("Average Waiting Time: %.2f\n", (double)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_turnaround_time / n);
}

// Function to schedule processes using Priority Scheduling algorithm
void priority(Process processes[], int n) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes by priority
    qsort(processes, n, sizeof(Process), comparePriority);

    // Calculate waiting and turnaround times
    for (int i = 0; i < n; i++) {
        processes[i].remaining = processes[i].burst;
        if (current_time < processes[i].arrival) {
            current_time = processes[i].arrival;
        }
        while (processes[i].remaining > 0) {
            current_time++;
            processes[i].remaining--;
            for (int j = i + 1; j < n; j++) {
                if (processes[j].remaining > 0 && processes[j].priority > processes[i].priority) {
                    Process temp = processes[i];
                    processes[i] = processes[j];
                    processes[j] = temp;
                }
            }
        }
        total_waiting_time += current_time - processes[i].arrival - processes[i].burst;
        total_turnaround_time += current_time - processes[i].arrival;
    }

    // Print results
    printf("Priority Scheduling:\n");
    printf("Average Waiting Time: %.2f\n", (double)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_turnaround_time / n);
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5, 1},
        {2, 1, 3, 2},
        {3, 2, 2, 3},
        {4, 4, 4, 4},
        {5, 5, 1, 5}
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // Schedule processes using FCFS algorithm
    fcfs(processes, n);

    // Schedule processes using SJF algorithm
    sjf(processes, n);

    // Schedule processes using Priority Scheduling algorithm
    priority(processes, n);

    return 0;
}