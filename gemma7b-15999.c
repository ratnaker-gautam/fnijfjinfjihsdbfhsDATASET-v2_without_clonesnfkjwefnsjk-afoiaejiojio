//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
};

void schedule(struct Process processes[], int n)
{
    // Calculate the total waiting time for each process
    for (int i = 0; i < n; i++) {
        processes[i].waitingTime = 0;
        for (int j = 0; j < i; j++) {
            if (processes[j].arrivalTime < processes[i].arrivalTime) {
                processes[i].waitingTime++;
            }
        }
    }

    // Calculate the turnaround time for each process
    for (int i = 0; i < n; i++) {
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
    }

    // Print the results
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, processes[i].waitingTime, processes[i].turnaroundTime);
    }
}

int main()
{
    // Create an array of processes
    struct Process processes[MAX_PROCESSES];

    // Initialize the processes
    processes[0].pid = 1;
    processes[0].arrivalTime = 0;
    processes[0].burstTime = 5;

    processes[1].pid = 2;
    processes[1].arrivalTime = 2;
    processes[1].burstTime = 4;

    processes[2].pid = 3;
    processes[2].arrivalTime = 4;
    processes[2].burstTime = 3;

    processes[3].pid = 4;
    processes[3].arrivalTime = 6;
    processes[3].burstTime = 2;

    processes[4].pid = 5;
    processes[4].arrivalTime = 8;
    processes[4].burstTime = 1;

    // Schedule the processes
    schedule(processes, MAX_PROCESSES);

    return 0;
}