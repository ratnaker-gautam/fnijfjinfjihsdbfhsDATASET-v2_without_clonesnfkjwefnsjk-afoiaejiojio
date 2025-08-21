//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 4
#define MAX_TIME 100

// Structure to represent a process
typedef struct {
    int pid;
    int burstTime;
} Process;

// Function to print process information
void printProcess(Process *processes, int numProcesses) {
    for (int i = 0; i < numProcesses; i++) {
        printf("Process %d: %d\n", i + 1, processes[i].burstTime);
    }
}

// Function to print the total CPU time consumed by all processes
void printTotalTime(Process *processes, int numProcesses) {
    int totalTime = 0;
    for (int i = 0; i < numProcesses; i++) {
        totalTime += processes[i].burstTime;
    }
    printf("Total CPU time consumed: %d\n", totalTime);
}

// Function to implement Round-Robin CPU scheduling
void roundRobin(Process *processes, int numProcesses) {
    int currentTime = 0;
    int remainingTime = 0;
    int i = 0;
    while (currentTime < MAX_TIME) {
        for (i = 0; i < numProcesses; i++) {
            if (remainingTime < processes[i].burstTime) {
                remainingTime = MAX_TIME;
            } else {
                remainingTime -= processes[i].burstTime;
            }
        }
        currentTime++;
    }
    printTotalTime(processes, numProcesses);
}

int main() {
    Process processes[MAX_PROCESS];

    // Initialize processes
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        processes[i].burstTime = i + 1;
    }

    // Print process information
    printf("Process ID\tBurst Time\n");
    printProcess(processes, MAX_PROCESS);

    // Implement Round-Robin CPU scheduling
    roundRobin(processes, MAX_PROCESS);

    return 0;
}