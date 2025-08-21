//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;         // Process ID
    int arrivalTime; // Arrival time
    int burstTime;    // Burst time
    int waitingTime; // Waiting time
    int turnaroundTime;// Turnaround time
} Process;

// Function to compare processes by arrival time
int compareArrivalTime(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrivalTime - p2->arrivalTime;
}

// Function to compare processes by burst time
int compareBurstTime(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->burstTime - p2->burstTime;
}

// Function to calculate waiting time
void calculateWaitingTime(Process processes[], int n) {
    processes[0].waitingTime = 0;
    for (int i = 1; i < n; i++) {
        processes[i].waitingTime = processes[i - 1].waitingTime + processes[i - 1].burstTime;
    }
}

// Function to calculate turnaround time
void calculateTurnaroundTime(Process processes[], int n) {
    for (int i = 0; i < n; i++) {
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
    }
}

// Function to print the scheduling results
void printSchedulingResults(Process processes[], int n) {
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].waitingTime, processes[i].turnaroundTime);
    }
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 2},
        {4, 6, 4},
        {5, 8, 1}
    };

    // Get the number of processes
    int n = sizeof(processes) / sizeof(processes[0]);

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);

    // Calculate waiting time
    calculateWaitingTime(processes, n);

    // Calculate turnaround time
    calculateTurnaroundTime(processes, n);

    // Print the scheduling results
    printSchedulingResults(processes, n);

    return 0;
}