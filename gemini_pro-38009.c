//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a process
typedef struct Process {
    int pid;        // Process ID
    int arrivalTime; // Arrival time
    int burstTime;   // Burst time
    int priority;    // Priority
} Process;

// Function to compare processes by arrival time
int compareArrivalTime(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p1->arrivalTime - p2->arrivalTime;
}

// Function to compare processes by priority
int comparePriority(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p2->priority - p1->priority;
}

// Function to calculate the average waiting time
float calculateAverageWaitingTime(Process processes[], int n) {
    float totalWaitingTime = 0;
    int waitingTime[n];

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);

    // Calculate the waiting time for each process
    for (int i = 0; i < n; i++) {
        if (i == 0) {
            waitingTime[i] = 0;
        } else {
            waitingTime[i] = processes[i].arrivalTime - processes[i - 1].arrivalTime;
        }
        totalWaitingTime += waitingTime[i];
    }

    // Return the average waiting time
    return totalWaitingTime / n;
}

// Function to calculate the average turnaround time
float calculateAverageTurnaroundTime(Process processes[], int n) {
    float totalTurnaroundTime = 0;
    int turnaroundTime[n];

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);

    // Calculate the turnaround time for each process
    for (int i = 0; i < n; i++) {
        turnaroundTime[i] = processes[i].burstTime + processes[i].arrivalTime;
        totalTurnaroundTime += turnaroundTime[i];
    }

    // Return the average turnaround time
    return totalTurnaroundTime / n;
}

// Function to print the Gantt chart
void printGanttChart(Process processes[], int n) {
    int time = 0;

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);

    // Print the Gantt chart
    printf("Gantt Chart:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: [%d, %d]\n", processes[i].pid, time, time + processes[i].burstTime);
        time += processes[i].burstTime;
    }
}

// Main function
int main() {
    // Initialize the processes
    Process processes[] = {
        {1, 0, 5, 2},
        {2, 3, 3, 1},
        {3, 6, 4, 3},
        {4, 9, 2, 4},
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);

    // Calculate the average waiting time
    float averageWaitingTime = calculateAverageWaitingTime(processes, n);

    // Calculate the average turnaround time
    float averageTurnaroundTime = calculateAverageTurnaroundTime(processes, n);

    // Print the results
    printf("Average waiting time: %.2f\n", averageWaitingTime);
    printf("Average turnaround time: %.2f\n", averageTurnaroundTime);
    printGanttChart(processes, n);

    return 0;
}