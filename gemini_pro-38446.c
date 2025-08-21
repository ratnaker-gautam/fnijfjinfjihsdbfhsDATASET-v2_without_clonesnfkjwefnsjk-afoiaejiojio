//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;         // Process ID
    int arrivalTime; // Arrival time
    int burstTime;   // Burst time
    int priority;    // Priority
    int remainingTime; // Remaining time
} Process;

// Comparison function for sorting processes by arrival time
int compareArrivalTime(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrivalTime - p2->arrivalTime;
}

// Comparison function for sorting processes by priority
int comparePriority(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p2->priority - p1->priority;
}

// Function to print the Gantt chart
void printGanttChart(Process *processes, int n) {
    int i, j;
    // Calculate the total execution time
    int totalTime = 0;
    for (i = 0; i < n; i++) {
        totalTime += processes[i].burstTime;
    }
    // Create a Gantt chart
    printf("Gantt Chart:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("|");
    for (i = 0; i < n; i++) {
        printf(" P%d |", processes[i].pid);
    }
    printf("\n--------------------------------------------------------------------------------\n");
    printf("|");
    for (i = 0; i < totalTime; i++) {
        for (j = 0; j < n; j++) {
            if (i >= processes[j].arrivalTime && i < processes[j].arrivalTime + processes[j].burstTime) {
                printf(" %d  |", processes[j].pid);
            } else {
                printf("    |");
            }
        }
    }
    printf("\n--------------------------------------------------------------------------------\n");
}

// Function to calculate the average waiting time
int calculateAverageWaitingTime(Process *processes, int n) {
    int i;
    int totalWaitingTime = 0;
    for (i = 0; i < n; i++) {
        totalWaitingTime += processes[i].remainingTime - processes[i].burstTime;
    }
    return totalWaitingTime / n;
}

// Function to calculate the average turnaround time
int calculateAverageTurnaroundTime(Process *processes, int n) {
    int i;
    int totalTurnaroundTime = 0;
    for (i = 0; i < n; i++) {
        totalTurnaroundTime += processes[i].remainingTime;
    }
    return totalTurnaroundTime / n;
}

// First-come first-served (FCFS) scheduling algorithm
void fcfs(Process *processes, int n) {
    int i;
    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);
    // Execute the processes
    for (i = 0; i < n; i++) {
        processes[i].remainingTime -= processes[i].burstTime;
    }
    // Print the Gantt chart
    printGanttChart(processes, n);
    // Calculate the average waiting time
    int averageWaitingTime = calculateAverageWaitingTime(processes, n);
    // Calculate the average turnaround time
    int averageTurnaroundTime = calculateAverageTurnaroundTime(processes, n);
    // Print the results
    printf("First-come first-served (FCFS)\n");
    printf("Average waiting time: %d\n", averageWaitingTime);
    printf("Average turnaround time: %d\n", averageTurnaroundTime);
}

// Shortest job first (SJF) scheduling algorithm
void sjf(Process *processes, int n) {
    int i, j;
    // Sort the processes by burst time
    qsort(processes, n, sizeof(Process), compareArrivalTime);
    // Execute the processes
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (processes[i].arrivalTime > processes[j].arrivalTime) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
        processes[i].remainingTime -= processes[i].burstTime;
    }
    // Print the Gantt chart
    printGanttChart(processes, n);
    // Calculate the average waiting time
    int averageWaitingTime = calculateAverageWaitingTime(processes, n);
    // Calculate the average turnaround time
    int averageTurnaroundTime = calculateAverageTurnaroundTime(processes, n);
    // Print the results
    printf("Shortest job first (SJF)\n");
    printf("Average waiting time: %d\n", averageWaitingTime);
    printf("Average turnaround time: %d\n", averageTurnaroundTime);
}

// Priority scheduling algorithm
void priority(Process *processes, int n) {
    int i, j;
    // Sort the processes by priority
    qsort(processes, n, sizeof(Process), comparePriority);
    // Execute the processes
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (processes[i].arrivalTime > processes[j].arrivalTime) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
        processes[i].remainingTime -= processes[i].burstTime;
    }
    // Print the Gantt chart
    printGanttChart(processes, n);
    // Calculate the average waiting time
    int averageWaitingTime = calculateAverageWaitingTime(processes, n);
    // Calculate the average turnaround time
    int averageTurnaroundTime = calculateAverageTurnaroundTime(processes, n);
    // Print the results
    printf("Priority scheduling\n");
    printf("Average waiting time: %d\n", averageWaitingTime);
    printf("Average turnaround time: %d\n", averageTurnaroundTime);
}

// Round-robin scheduling algorithm
void roundRobin(Process *processes, int n) {
    int i, j;
    int timeQuantum = 1;
    // Execute the processes
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (processes[i].arrivalTime > processes[j].arrivalTime) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
        while (processes[i].remainingTime > 0) {
            if (processes[i].remainingTime > timeQuantum) {
                processes[i].remainingTime -= timeQuantum;
            } else {
                processes[i].remainingTime = 0;
            }
        }
    }
    // Print the Gantt chart
    printGanttChart(processes, n);
    // Calculate the average waiting time
    int averageWaitingTime = calculateAverageWaitingTime(processes, n);
    // Calculate the average turnaround time
    int averageTurnaroundTime = calculateAverageTurnaroundTime(processes, n);
    // Print the results
    printf("Round-robin scheduling\n");
    printf("Average waiting time: %d\n", averageWaitingTime);
    printf("Average turnaround time: %d\n", averageTurnaroundTime);
}

// Main function
int main() {
    // Create a set of processes
    Process processes[] = {
        {1, 0, 5, 3},
        {2, 1, 7, 2},
        {3, 2, 4, 1},
        {4, 4, 8, 4},
        {5, 6, 3, 5}
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // FCFS scheduling algorithm
    fcfs(processes, n);

    // SJF scheduling algorithm
    sjf(processes, n);

    // Priority scheduling algorithm
    priority(processes, n);

    // Round-robin scheduling algorithm
    roundRobin(processes, n);

    return 0;
}