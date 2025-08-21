//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int id;         // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority
    int remaining;  // Remaining burst time
} Process;

// Comparator function for sorting processes by arrival time
int compareArrival(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;
    return pa->arrival - pb->arrival;
}

// Comparator function for sorting processes by remaining burst time
int compareRemaining(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;
    return pa->remaining - pb->remaining;
}

// Comparator function for sorting processes by priority
int comparePriority(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;
    return pa->priority - pb->priority;
}

// Function to find the waiting time for each process
void calculateWaitingTime(Process processes[], int n) {
    int waitingTime[n];
    waitingTime[0] = 0;  // Waiting time for the first process is always 0

    // Calculate waiting time for each process
    for (int i = 1; i < n; i++) {
        // Waiting time for the current process is the sum of waiting time for the previous process and its burst time
        waitingTime[i] = waitingTime[i - 1] + processes[i - 1].burst;
    }

    // Print the waiting time for each process
    printf("Process\tArrival Time\tBurst Time\tPriority\tWaiting Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].arrival, processes[i].burst, processes[i].priority, waitingTime[i]);
    }
}

// Function to find the turnaround time for each process
void calculateTurnaroundTime(Process processes[], int n) {
    int turnaroundTime[n];

    // Calculate turnaround time for each process
    for (int i = 0; i < n; i++) {
        // Turnaround time for the current process is the sum of its waiting time and burst time
        turnaroundTime[i] = processes[i].burst + processes[i].remaining;
    }

    // Print the turnaround time for each process
    printf("\nProcess\tArrival Time\tBurst Time\tPriority\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].arrival, processes[i].burst, processes[i].priority, turnaroundTime[i]);
    }
}

// Function to find the average waiting time and average turnaround time
void calculateAverageTime(Process processes[], int n) {
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Calculate total waiting time and total turnaround time
    for (int i = 0; i < n; i++) {
        totalWaitingTime += processes[i].remaining;
        totalTurnaroundTime += processes[i].burst + processes[i].remaining;
    }

    // Calculate average waiting time and average turnaround time
    float averageWaitingTime = (float)totalWaitingTime / n;
    float averageTurnaroundTime = (float)totalTurnaroundTime / n;

    // Print the average waiting time and average turnaround time
    printf("\nAverage Waiting Time: %.2f\n", averageWaitingTime);
    printf("Average Turnaround Time: %.2f\n", averageTurnaroundTime);
}

// Function to simulate FCFS scheduling algorithm
void fcfsScheduling(Process processes[], int n) {
    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrival);

    // Calculate waiting time and turnaround time for each process
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);
    calculateAverageTime(processes, n);
}

// Function to simulate SJF scheduling algorithm
void sjfScheduling(Process processes[], int n) {
    // Sort processes by burst time
    qsort(processes, n, sizeof(Process), compareRemaining);

    // Calculate waiting time and turnaround time for each process
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);
    calculateAverageTime(processes, n);
}

// Function to simulate priority scheduling algorithm
void priorityScheduling(Process processes[], int n) {
    // Sort processes by priority
    qsort(processes, n, sizeof(Process), comparePriority);

    // Calculate waiting time and turnaround time for each process
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);
    calculateAverageTime(processes, n);
}

// Function to simulate RR scheduling algorithm
void rrScheduling(Process processes[], int n) {
    int quantum = 4;  // Time quantum

    // Create a queue to store the processes
    int queue[n];
    int head = 0;
    int tail = 0;

    // Initialize the queue
    for (int i = 0; i < n; i++) {
        queue[tail++] = i;
    }

    // Simulate RR scheduling algorithm
    while (head != tail) {
        int currentProcess = queue[head++];

        // If the remaining burst time of the current process is greater than the quantum,
        // then reduce the remaining burst time by the quantum and move the process to the end of the queue
        if (processes[currentProcess].remaining > quantum) {
            processes[currentProcess].remaining -= quantum;
            queue[tail++] = currentProcess;
        }
        // Otherwise, the current process is completed
        else {
            processes[currentProcess].remaining = 0;
        }
    }

    // Calculate waiting time and turnaround time for each process
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);
    calculateAverageTime(processes, n);
}

// Main function
int main() {
    // Create a set of processes
    Process processes[] = {
        {1, 0, 6, 1},
        {2, 1, 8, 2},
        {3, 2, 4, 3},
        {4, 3, 5, 4},
        {5, 4, 2, 5},
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // Simulate FCFS scheduling algorithm
    printf("FCFS Scheduling Algorithm:\n");
    fcfsScheduling(processes, n);

    // Simulate SJF scheduling algorithm
    printf("\nSJF Scheduling Algorithm:\n");
    sjfScheduling(processes, n);

    // Simulate priority scheduling algorithm
    printf("\nPriority Scheduling Algorithm:\n");
    priorityScheduling(processes, n);

    // Simulate RR scheduling algorithm
    printf("\nRR Scheduling Algorithm:\n");
    rrScheduling(processes, n);

    return 0;
}