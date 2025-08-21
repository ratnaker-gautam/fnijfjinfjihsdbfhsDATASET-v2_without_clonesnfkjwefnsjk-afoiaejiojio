//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a process
typedef struct Process {
    int pid;            // Process ID
    int arrivalTime;    // Arrival time of the process
    int burstTime;     // Burst time of the process
    int priority;      // Priority of the process
    int waitingTime;   // Waiting time of the process
    int turnaroundTime;// Turnaround time of the process
} Process;

// Function to compare processes by arrival time
int compareArrivalTime(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->arrivalTime - p2->arrivalTime;
}

// Function to compare processes by burst time
int compareBurstTime(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->burstTime - p2->burstTime;
}

// Function to compare processes by priority
int comparePriority(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->priority - p2->priority;
}

// Function to calculate the waiting time of processes
void calculateWaitingTime(Process* processes, int n) {
    processes[0].waitingTime = 0;
    for (int i = 1; i < n; i++) {
        processes[i].waitingTime = processes[i-1].waitingTime + processes[i-1].burstTime;
    }
}

// Function to calculate the turnaround time of processes
void calculateTurnaroundTime(Process* processes, int n) {
    for (int i = 0; i < n; i++) {
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
    }
}

// Function to print the scheduling results
void printSchedulingResults(Process* processes, int n) {
    printf("\nScheduling Results:\n");
    printf("--------------------------------------------------------------------\n");
    printf("| PID | Arrival Time | Burst Time | Priority | Waiting Time | Turnaround Time |\n");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("| %2d  | %8d       | %8d       | %7d     | %10d         | %13d           |\n",
            processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].priority,
            processes[i].waitingTime, processes[i].turnaroundTime);
    }
    printf("--------------------------------------------------------------------\n");
}

// Function to simulate First Come First Served (FCFS) scheduling algorithm
void simulateFCFS(Process* processes, int n) {
    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compareArrivalTime);

    // Calculate the waiting time and turnaround time of the processes
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);

    // Print the scheduling results
    printSchedulingResults(processes, n);
}

// Function to simulate Shortest Job First (SJF) scheduling algorithm
void simulateSJF(Process* processes, int n) {
    // Sort the processes by burst time
    qsort(processes, n, sizeof(Process), compareBurstTime);

    // Calculate the waiting time and turnaround time of the processes
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);

    // Print the scheduling results
    printSchedulingResults(processes, n);
}

// Function to simulate Priority scheduling algorithm
void simulatePriority(Process* processes, int n) {
    // Sort the processes by priority
    qsort(processes, n, sizeof(Process), comparePriority);

    // Calculate the waiting time and turnaround time of the processes
    calculateWaitingTime(processes, n);
    calculateTurnaroundTime(processes, n);

    // Print the scheduling results
    printSchedulingResults(processes, n);
}

// Function to simulate Round Robin (RR) scheduling algorithm with a given time quantum
void simulateRR(Process* processes, int n, int timeQuantum) {
    int remainingTime[n];
    int completedProcesses = 0;

    // Initialize the remaining time of each process to its burst time
    for (int i = 0; i < n; i++) {
        remainingTime[i] = processes[i].burstTime;
    }

    int currentTime = 0;
    int currentProcess = 0;

    // Loop until all processes are completed
    while (completedProcesses < n) {
        // Check if the current process has remaining time
        if (remainingTime[currentProcess] > 0) {
            // Decrement the remaining time of the current process by the time quantum
            remainingTime[currentProcess] -= timeQuantum;

            // Increment the current time
            currentTime += timeQuantum;

            // Check if the current process has completed
            if (remainingTime[currentProcess] == 0) {
                // Calculate the waiting time and turnaround time of the completed process
                processes[currentProcess].waitingTime = currentTime - processes[currentProcess].arrivalTime - processes[currentProcess].burstTime;
                processes[currentProcess].turnaroundTime = currentTime - processes[currentProcess].arrivalTime;

                // Increment the number of completed processes
                completedProcesses++;
            }
        }

        // Move to the next process
        currentProcess = (currentProcess + 1) % n;
    }

    // Print the scheduling results
    printSchedulingResults(processes, n);
}

int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5, 3},
        {2, 2, 10, 2},
        {3, 4, 5, 1},
        {4, 6, 8, 4}
    };

    int n = sizeof(processes) / sizeof(processes[0]);

    // Simulate FCFS scheduling algorithm
    simulateFCFS(processes, n);

    // Simulate SJF scheduling algorithm
    simulateSJF(processes, n);

    // Simulate Priority scheduling algorithm
    simulatePriority(processes, n);

    // Simulate RR scheduling algorithm with a time quantum of 3
    simulateRR(processes, n, 3);

    return 0;
}