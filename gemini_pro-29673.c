//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;  // Process ID
    int at;   // Arrival time
    int bt;   // Burst time
    int ct;   // Completion time
    int tat;  // Turnaround time
    int wt;   // Waiting time
} Process;

// Function to compare processes by arrival time
int compareArrivalTime(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->at - p2->at;
}

// Function to compare processes by burst time
int compareBurstTime(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->bt - p2->bt;
}

// Function to calculate turnaround time and waiting time
void calculateTimes(Process processes[], int n) {
    processes[0].ct = processes[0].at + processes[0].bt;
    processes[0].tat = processes[0].ct - processes[0].at;
    processes[0].wt = processes[0].tat - processes[0].bt;

    for (int i = 1; i < n; i++) {
        processes[i].ct = processes[i-1].ct + processes[i].bt;
        processes[i].tat = processes[i].ct - processes[i].at;
        processes[i].wt = processes[i].tat - processes[i].bt;
    }
}

// Function to print the scheduling algorithm results
void printResults(Process processes[], int n) {
    printf("Process ID\tArrival Time\tBurst Time\tCompletion Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].at, processes[i].bt, processes[i].ct, processes[i].tat, processes[i].wt);
    }
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 6},
        {4, 6, 4},
        {5, 8, 2}
    };

    // Sort the processes by arrival time
    qsort(processes, 5, sizeof(Process), compareArrivalTime);

    // Calculate turnaround time and waiting time
    calculateTimes(processes, 5);

    // Print the results
    printResults(processes, 5);

    return 0;
}