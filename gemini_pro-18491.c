//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;        // Process ID
    int arrival;   // Arrival time
    int burst;     // Burst time
    int priority;  // Priority
    int remaining; // Remaining burst time
} Process;

// Compare function for sorting processes by arrival time
int compareArrival(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival - p2->arrival;
}

// Compare function for sorting processes by priority
int comparePriority(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->priority - p2->priority;
}

// Round Robin scheduling algorithm
void roundRobin(Process *processes, int n, int quantum) {
    int time = 0;
    int gantt[100];
    int ganttIndex = 0;
    int waitingTime[n];
    int turnaroundTime[n];

    // Initialize waiting and turnaround times
    for (int i = 0; i < n; i++) {
        waitingTime[i] = 0;
        turnaroundTime[i] = 0;
    }

    // Schedule processes using Round Robin
    while (time < 100) {
        for (int i = 0; i < n; i++) {
            // Check if the process has arrived
            if (processes[i].arrival <= time && processes[i].remaining > 0) {
                // Execute the process for the specified quantum
                if (quantum < processes[i].remaining) {
                    gantt[ganttIndex++] = i;
                    processes[i].remaining -= quantum;
                    time += quantum;
                } else {
                    gantt[ganttIndex++] = i;
                    time += processes[i].remaining;
                    processes[i].remaining = 0;
                    turnaroundTime[i] = time - processes[i].arrival;
                }
            }
        }
    }

    // Calculate waiting times
    for (int i = 0; i < n; i++) {
        waitingTime[i] = turnaroundTime[i] - processes[i].burst;
    }

    // Print results
    printf("Process\tArrival\tBurst\tPriority\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrival, processes[i].burst, processes[i].priority, waitingTime[i], turnaroundTime[i]);
    }
}

// Main function
int main() {
    // Create a set of processes
    Process processes[] = {
        {1, 0, 5, 2},
        {2, 2, 3, 1},
        {3, 4, 6, 3},
        {4, 6, 4, 4}
    };

    // Number of processes
    int n = sizeof(processes) / sizeof(Process);

    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrival);

    // Round Robin scheduling
    roundRobin(processes, n, 2);

    return 0;
}