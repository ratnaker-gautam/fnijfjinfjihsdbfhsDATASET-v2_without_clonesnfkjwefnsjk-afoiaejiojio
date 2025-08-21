//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int waitingTime;
    int turnaroundTime;
    int priority;
};

int main() {
    // Let's imagine we have a group of mischievous processes ready to get scheduled!
    struct Process processes[] = {
        {1, 0, 5, 5, 0, 0, 1},
        {2, 2, 3, 3, 0, 0, 3},
        {3, 3, 4, 4, 0, 0, 2},
        {4, 4, 2, 2, 0, 0, 4}
    };

    int numProcesses = sizeof(processes) / sizeof(processes[0]);
    int totalTime = 0;

    // FCFS (First Come, First Served): The granddaddy of scheduling algorithms!
    printf("**FCFS: The Line-Up of Impatience**\n");
    for (int i = 0; i < numProcesses; i++) {
        totalTime += processes[i].burstTime;
        processes[i].turnaroundTime = totalTime;
        processes[i].waitingTime = processes[i].turnaroundTime - processes[i].burstTime;
        printf("Process %d: Turnaround Time = %d, Waiting Time = %d\n", processes[i].pid, processes[i].turnaroundTime, processes[i].waitingTime);
    }

    // SJF (Shortest Job First): For the speedy and efficient!
    printf("\n**SJF: The Race Against Time**\n");
    for (int i = 0; i < numProcesses - 1; i++) {
        for (int j = i + 1; j < numProcesses; j++) {
            if (processes[i].burstTime > processes[j].burstTime) {
                struct Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    totalTime = 0;
    for (int i = 0; i < numProcesses; i++) {
        totalTime += processes[i].burstTime;
        processes[i].turnaroundTime = totalTime;
        processes[i].waitingTime = processes[i].turnaroundTime - processes[i].burstTime;
        printf("Process %d: Turnaround Time = %d, Waiting Time = %d\n", processes[i].pid, processes[i].turnaroundTime, processes[i].waitingTime);
    }

    // RR (Round Robin): A slice of time for everyone!
    printf("\n**RR: The Fairground Ride**\n");
    int timeQuantum = 2;
    bool done[numProcesses];
    for (int i = 0; i < numProcesses; i++) {
        done[i] = false;
    }

    int currentProcess = 0;
    while (true) {
        if (!done[currentProcess]) {
            if (processes[currentProcess].remainingTime > timeQuantum) {
                processes[currentProcess].remainingTime -= timeQuantum;
                totalTime += timeQuantum;
                processes[currentProcess].waitingTime = totalTime - processes[currentProcess].burstTime;
            } else {
                processes[currentProcess].remainingTime = 0;
                processes[currentProcess].turnaroundTime = totalTime;
                processes[currentProcess].waitingTime = processes[currentProcess].turnaroundTime - processes[currentProcess].burstTime;
                done[currentProcess] = true;
            }
        }

        currentProcess = (currentProcess + 1) % numProcesses;

        bool allDone = true;
        for (int i = 0; i < numProcesses; i++) {
            if (!done[i]) {
                allDone = false;
            }
        }

        if (allDone) {
            break;
        }
    }

    for (int i = 0; i < numProcesses; i++) {
        printf("Process %d: Turnaround Time = %d, Waiting Time = %d\n", processes[i].pid, processes[i].turnaroundTime, processes[i].waitingTime);
    }

    return 0;
}