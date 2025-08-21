//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority
    int waiting;    // Waiting time
    int turnaround; // Turnaround time
} Process;

// Function to compare processes by arrival time
int compareArrival(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival - p2->arrival;
}

// Function to compare processes by priority
int comparePriority(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->priority - p2->priority;
}

// Function to compare processes by pid
int comparePid(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->pid - p2->pid;
}

// Function to calculate the waiting time for all processes
void calculateWaitingTime(Process *processes, int n) {
    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrival);

    // Initialize the waiting time of the first process to 0
    processes[0].waiting = 0;

    // Calculate the waiting time of the remaining processes
    for (int i = 1; i < n; i++) {
        processes[i].waiting = processes[i - 1].waiting + processes[i - 1].burst;
    }
}

// Function to calculate the turnaround time for all processes
void calculateTurnaroundTime(Process *processes, int n) {
    // Calculate the turnaround time of each process
    for (int i = 0; i < n; i++) {
        processes[i].turnaround = processes[i].waiting + processes[i].burst;
    }
}

// Function to print the scheduling results
void printSchedulingResults(Process *processes, int n) {
    // Sort processes by pid
    qsort(processes, n, sizeof(Process), comparePid);

    // Print the scheduling results
    printf("Process\tArrival\tBurst\tPriority\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].arrival, processes[i].burst, processes[i].priority, processes[i].waiting, processes[i].turnaround);
    }
}

// Function to calculate the average waiting time and turnaround time
void calculateAverageWaitingAndTurnaroundTime(Process *processes, int n) {
    // Calculate the average waiting time
    int totalWaitingTime = 0;
    for (int i = 0; i < n; i++) {
        totalWaitingTime += processes[i].waiting;
    }
    float avgWaitingTime = (float)totalWaitingTime / n;

    // Calculate the average turnaround time
    int totalTurnaroundTime = 0;
    for (int i = 0; i < n; i++) {
        totalTurnaroundTime += processes[i].turnaround;
    }
    float avgTurnaroundTime = (float)totalTurnaroundTime / n;

    // Print the average waiting time and turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Recursive function to find the next process to schedule
Process* nextProcess(Process *processes, int n, int time) {
    // Find the process with the highest priority that has arrived
    Process *next = NULL;
    for (int i = 0; i < n; i++) {
        if (processes[i].arrival <= time && (next == NULL || processes[i].priority > next->priority)) {
            next = &processes[i];
        }
    }

    // If no process has arrived, return NULL
    if (next == NULL) {
        return NULL;
    }

    // Remove the process from the list of processes
    for (int i = 0; i < n; i++) {
        if (&processes[i] == next) {
            processes[i] = processes[n - 1];
            n--;
            break;
        }
    }

    // Return the next process to schedule
    return next;
}

// Function to schedule processes using the priority scheduling algorithm
void priorityScheduling(Process *processes, int n) {
    int time = 0;
    while (n > 0) {
        // Find the next process to schedule
        Process *next = nextProcess(processes, n, time);

        // If no process has arrived, skip
        if (next == NULL) {
            time++;
            continue;
        }

        // Schedule the process
        printf("Scheduling process %d at time %d\n", next->pid, time);
        time += next->burst;
    }

    // Calculate the waiting time and turnaround time for all processes
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);

    // Print the scheduling results
    printSchedulingResults(processes, n);

    // Calculate the average waiting time and turnaround time
    calculateAverageWaitingAndTurnaroundTime(processes, n);
}

int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5, 3},
        {2, 2, 3, 1},
        {3, 4, 4, 2},
        {4, 6, 2, 4}
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrival);

    // Schedule processes using the priority scheduling algorithm
    priorityScheduling(processes, n);

    return 0;
}