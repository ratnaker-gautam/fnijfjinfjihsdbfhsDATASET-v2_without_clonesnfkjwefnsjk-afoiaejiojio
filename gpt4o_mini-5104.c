//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int waiting;    // Waiting time
    int turnaround; // Turnaround time
} Process;

void findWaitingTimeFCFS(Process proc[], int n) {
    proc[0].waiting = 0;
    for (int i = 1; i < n; i++) {
        proc[i].waiting = proc[i - 1].waiting + proc[i - 1].burst;
    }
}

void findTurnaroundTimeFCFS(Process proc[], int n) {
    for (int i = 0; i < n; i++) {
        proc[i].turnaround = proc[i].burst + proc[i].waiting;
    }
}

void findWaitingTimeSJN(Process proc[], int n) {
    int completed = 0, currentTime = 0;
    while (completed < n) {
        int minIndex = -1;
        int minBurst = 9999; // Simulate infinite burst time
        for (int i = 0; i < n; i++) {
            if (proc[i].arrival <= currentTime && proc[i].waiting == 0 && proc[i].burst < minBurst) {
                minBurst = proc[i].burst;
                minIndex = i;
            }
        }
        if (minIndex != -1) {
            proc[minIndex].waiting = currentTime - proc[minIndex].arrival;
            currentTime += proc[minIndex].burst;
            completed++;
        } else {
            currentTime++;
        }
    }
}

void findTurnaroundTimeSJN(Process proc[], int n) {
    for (int i = 0; i < n; i++) {
        proc[i].turnaround = proc[i].burst + proc[i].waiting;
    }
}

void findWaitingTimeRR(Process proc[], int n, int quantum) {
    int remainingBurst[n];
    for (int i = 0; i < n; i++) {
        remainingBurst[i] = proc[i].burst;
        proc[i].waiting = 0;
    }
    
    int completed = 0;
    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (remainingBurst[i] > 0) {
                if (remainingBurst[i] > quantum) {
                    proc[i].waiting += (quantum);
                    remainingBurst[i] -= quantum;
                } else {
                    proc[i].waiting += remainingBurst[i];
                    remainingBurst[i] = 0;
                    completed++;
                }
            }
        }
    }
}

void findTurnaroundTimeRR(Process proc[], int n) {
    for (int i = 0; i < n; i++) {
        proc[i].turnaround = proc[i].burst + proc[i].waiting;
    }
}

void printProcesses(Process proc[], int n) {
    printf("PID\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", 
               proc[i].pid, 
               proc[i].arrival, 
               proc[i].burst, 
               proc[i].waiting, 
               proc[i].turnaround);
    }
}

int main() {
    int n = 5;
    Process proc[] = {
        {1, 0, 5},
        {2, 1, 3},
        {3, 2, 8},
        {4, 3, 6},
        {5, 4, 2}
    };

    // FCFS Scheduling
    findWaitingTimeFCFS(proc, n);
    findTurnaroundTimeFCFS(proc, n);
    printf("First-Come, First-Served Scheduling:\n");
    printProcesses(proc, n);

    // Reset processes for SJN
    proc[0] = (Process){1, 0, 5};
    proc[1] = (Process){2, 1, 3};
    proc[2] = (Process){3, 2, 8};
    proc[3] = (Process){4, 3, 6};
    proc[4] = (Process){5, 4, 2};

    // SJN Scheduling
    findWaitingTimeSJN(proc, n);
    findTurnaroundTimeSJN(proc, n);
    printf("\nShortest Job Next Scheduling:\n");
    printProcesses(proc, n);

    // Reset processes for Round Robin
    proc[0] = (Process){1, 0, 5};
    proc[1] = (Process){2, 1, 3};
    proc[2] = (Process){3, 2, 8};
    proc[3] = (Process){4, 3, 6};
    proc[4] = (Process){5, 4, 2};

    // Round Robin Scheduling with a time quantum of 3
    int quantum = 3;
    findWaitingTimeRR(proc, n, quantum);
    findTurnaroundTimeRR(proc, n);
    printf("\nRound Robin Scheduling:\n");
    printProcesses(proc, n);

    return 0;
}