//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int id;         // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority
} Process;

// Function to compare processes by arrival time
int compareArrival(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival - p2->arrival;
}

// Function to compare processes by burst time
int compareBurst(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->burst - p2->burst;
}

// Function to compare processes by priority
int comparePriority(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->priority - p2->priority;
}

// Function to sort processes by arrival time
void sortByArrival(Process *processes, int numProcesses) {
    qsort(processes, numProcesses, sizeof(Process), compareArrival);
}

// Function to sort processes by burst time
void sortByBurst(Process *processes, int numProcesses) {
    qsort(processes, numProcesses, sizeof(Process), compareBurst);
}

// Function to sort processes by priority
void sortByPriority(Process *processes, int numProcesses) {
    qsort(processes, numProcesses, sizeof(Process), comparePriority);
}

// Function to print processes
void printProcesses(Process *processes, int numProcesses) {
    printf("Processes:\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("Process %d: arrival=%d, burst=%d, priority=%d\n",
            processes[i].id, processes[i].arrival, processes[i].burst, processes[i].priority);
    }
}

// Function to simulate FCFS scheduling algorithm
void fcfs(Process *processes, int numProcesses) {
    int currentTime = 0;
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Sort processes by arrival time
    sortByArrival(processes, numProcesses);

    // Loop through all processes
    for (int i = 0; i < numProcesses; i++) {
        // Calculate waiting time
        int waitingTime = currentTime - processes[i].arrival;

        // Calculate turnaround time
        int turnaroundTime = waitingTime + processes[i].burst;

        // Update total waiting time and total turnaround time
        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;

        // Print process information
        printf("Process %d: waiting time=%d, turnaround time=%d\n",
            processes[i].id, waitingTime, turnaroundTime);

        // Update current time
        currentTime += processes[i].burst;
    }

    // Calculate average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / numProcesses;
    float avgTurnaroundTime = (float)totalTurnaroundTime / numProcesses;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Function to simulate SJF scheduling algorithm
void sjf(Process *processes, int numProcesses) {
    int currentTime = 0;
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Sort processes by burst time
    sortByBurst(processes, numProcesses);

    // Loop through all processes
    for (int i = 0; i < numProcesses; i++) {
        // Calculate waiting time
        int waitingTime = currentTime - processes[i].arrival;

        // Calculate turnaround time
        int turnaroundTime = waitingTime + processes[i].burst;

        // Update total waiting time and total turnaround time
        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;

        // Print process information
        printf("Process %d: waiting time=%d, turnaround time=%d\n",
            processes[i].id, waitingTime, turnaroundTime);

        // Update current time
        currentTime += processes[i].burst;
    }

    // Calculate average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / numProcesses;
    float avgTurnaroundTime = (float)totalTurnaroundTime / numProcesses;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Function to simulate priority scheduling algorithm
void priority(Process *processes, int numProcesses) {
    int currentTime = 0;
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Sort processes by priority
    sortByPriority(processes, numProcesses);

    // Loop through all processes
    for (int i = 0; i < numProcesses; i++) {
        // Calculate waiting time
        int waitingTime = currentTime - processes[i].arrival;

        // Calculate turnaround time
        int turnaroundTime = waitingTime + processes[i].burst;

        // Update total waiting time and total turnaround time
        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;

        // Print process information
        printf("Process %d: waiting time=%d, turnaround time=%d\n",
            processes[i].id, waitingTime, turnaroundTime);

        // Update current time
        currentTime += processes[i].burst;
    }

    // Calculate average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / numProcesses;
    float avgTurnaroundTime = (float)totalTurnaroundTime / numProcesses;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

int main() {
    // Create processes
    Process processes[] = {
        {1, 0, 5, 1},
        {2, 2, 3, 2},
        {3, 4, 4, 3}
    };
    int numProcesses = sizeof(processes) / sizeof(Process);

    // Print original processes
    printf("Original processes:\n");
    printProcesses(processes, numProcesses);

    // Simulate FCFS scheduling algorithm
    printf("\nFCFS scheduling algorithm:\n");
    fcfs(processes, numProcesses);

    // Simulate SJF scheduling algorithm
    printf("\nSJF scheduling algorithm:\n");
    sjf(processes, numProcesses);

    // Simulate priority scheduling algorithm
    printf("\nPriority scheduling algorithm:\n");
    priority(processes, numProcesses);

    return 0;
}