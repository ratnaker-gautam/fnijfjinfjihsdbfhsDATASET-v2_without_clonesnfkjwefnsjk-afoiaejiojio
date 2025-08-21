//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

struct process {
    int id;
    int arrivalTime;
    int burstTime;
    int waitingTime;
    int turnAroundTime;
};

void calculateWaitingTime(struct process *processes) {
    processes->waitingTime = processes->arrivalTime - processes->burstTime;
}

void calculateTurnAroundTime(struct process *processes) {
    processes->turnAroundTime = processes->waitingTime + processes->burstTime;
}

void sortProcesses(struct process *processes) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = i + 1; j < MAX; j++) {
            if (processes[i].arrivalTime > processes[j].arrivalTime) {
                struct process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

int main() {
    struct process processes[MAX];

    // Initialize processes
    processes[0].id = 0;
    processes[0].arrivalTime = 0;
    processes[0].burstTime = 5;

    processes[1].id = 1;
    processes[1].arrivalTime = 2;
    processes[1].burstTime = 3;

    processes[2].id = 2;
    processes[2].arrivalTime = 4;
    processes[2].burstTime = 4;

    processes[3].id = 3;
    processes[3].arrivalTime = 6;
    processes[3].burstTime = 2;

    // Calculate waiting time and turn around time
    calculateWaitingTime(processes);
    calculateTurnAroundTime(processes);

    // Sort processes by arrival time
    sortProcesses(processes);

    // Print processes
    for (int i = 0; i < MAX; i++) {
        printf("Process ID: %d, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turn Around Time: %d\n", processes[i].id, processes[i].arrivalTime, processes[i].burstTime, processes[i].waitingTime, processes[i].turnAroundTime);
    }

    return 0;
}