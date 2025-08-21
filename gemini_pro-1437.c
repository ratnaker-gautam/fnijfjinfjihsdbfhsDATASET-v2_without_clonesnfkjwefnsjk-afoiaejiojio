//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Define the process structure
typedef struct process {
    int pid;         // Process ID
    int arrivalTime; // Arrival time
    int burstTime;    // Burst time
    int priority;     // Priority
    int remainingTime; // Remaining time
    int waitingTime;  // Waiting time
    int turnaroundTime; // Turnaround time
} process;

// Function to compare processes based on arrival time
int compareArrivalTime(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->arrivalTime - p2->arrivalTime;
}

// Function to compare processes based on burst time
int compareBurstTime(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->burstTime - p2->burstTime;
}

// Function to compare processes based on priority
int comparePriority(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->priority - p2->priority;
}

// Function to perform FCFS scheduling
void fcfs(process *processes, int n) {
    // Sort processes based on arrival time
    qsort(processes, n, sizeof(process), compareArrivalTime);

    // Initialize variables
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Calculate waiting and turnaround time for each process
    for (int i = 0; i < n; i++) {
        processes[i].waitingTime = totalWaitingTime;
        totalWaitingTime += processes[i].burstTime;
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
        totalTurnaroundTime += processes[i].turnaroundTime;
    }

    // Print results
    printf("FCFS Scheduling\n");
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].waitingTime, processes[i].turnaroundTime);
    }
    printf("Average waiting time: %.2f\n", (float)totalWaitingTime / n);
    printf("Average turnaround time: %.2f\n", (float)totalTurnaroundTime / n);
}

// Function to perform SJF scheduling
void sjf(process *processes, int n) {
    // Sort processes based on burst time
    qsort(processes, n, sizeof(process), compareBurstTime);

    // Initialize variables
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Calculate waiting and turnaround time for each process
    for (int i = 0; i < n; i++) {
        processes[i].waitingTime = totalWaitingTime;
        totalWaitingTime += processes[i].burstTime;
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
        totalTurnaroundTime += processes[i].turnaroundTime;
    }

    // Print results
    printf("SJF Scheduling\n");
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].waitingTime, processes[i].turnaroundTime);
    }
    printf("Average waiting time: %.2f\n", (float)totalWaitingTime / n);
    printf("Average turnaround time: %.2f\n", (float)totalTurnaroundTime / n);
}

// Function to perform priority scheduling
void priority(process *processes, int n) {
    // Sort processes based on priority
    qsort(processes, n, sizeof(process), comparePriority);

    // Initialize variables
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Calculate waiting and turnaround time for each process
    for (int i = 0; i < n; i++) {
        processes[i].waitingTime = totalWaitingTime;
        totalWaitingTime += processes[i].burstTime;
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
        totalTurnaroundTime += processes[i].turnaroundTime;
    }

    // Print results
    printf("Priority Scheduling\n");
    printf("Process ID\tArrival Time\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].priority, processes[i].waitingTime, processes[i].turnaroundTime);
    }
    printf("Average waiting time: %.2f\n", (float)totalWaitingTime / n);
    printf("Average turnaround time: %.2f\n", (float)totalTurnaroundTime / n);
}

// Main function
int main() {
    // Initialize processes
    process processes[] = {
        {1, 0, 5, 1},
        {2, 2, 3, 2},
        {3, 4, 4, 3},
        {4, 6, 2, 4},
        {5, 8, 1, 1}
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // Perform FCFS scheduling
    fcfs(processes, n);

    // Perform SJF scheduling
    sjf(processes, n);

    // Perform priority scheduling
    priority(processes, n);

    return 0;
}