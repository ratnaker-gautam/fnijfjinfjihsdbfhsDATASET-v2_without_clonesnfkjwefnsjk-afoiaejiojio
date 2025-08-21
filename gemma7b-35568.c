//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct process {
    int id;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
    int completed;
};

void simulateCPUScheduling() {
    // Create an array of processes
    struct process processes[MAX_PROCESSES];

    // Initialize the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].burstTime = rand() % 10;
        processes[i].waitingTime = 0;
        processes[i].turnaroundTime = 0;
        processes[i].completed = 0;
    }

    // Set the clock
    clock_t start = clock();

    // Round Robin scheduling
    int currentProcess = 0;
    while (!processes[currentProcess].completed) {
        processes[currentProcess].waitingTime++;
        currentProcess = (currentProcess + 1) % MAX_PROCESSES;
    }

    // Calculate the turnaround time for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].burstTime;
    }

    // Print the results
    printf("Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].burstTime, processes[i].waitingTime, processes[i].turnaroundTime);
    }

    // Calculate the average turnaround time
    int averageTurnaroundTime = 0;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        averageTurnaroundTime += processes[i].turnaroundTime;
    }
    averageTurnaroundTime /= MAX_PROCESSES;

    // Print the average turnaround time
    printf("Average Turnaround Time: %d\n", averageTurnaroundTime);
}

int main() {
    simulateCPUScheduling();

    return 0;
}