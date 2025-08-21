//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROC 5

typedef struct Process {
    int id;
    int arrivalTime;
    int serviceTime;
    int completionTime;
    int waitingTime;
} Process;

void schedule(Process processes[]) {
    // Calculate the total time
    int totalTime = 0;
    for (int i = 0; i < MAX_PROC; i++) {
        totalTime += processes[i].serviceTime;
    }

    // Create a queue for the processes
    int queue[MAX_PROC];
    for (int i = 0; i < MAX_PROC; i++) {
        queue[i] = -1;
    }

    // Simulate the clock
    int currentTime = 0;
    for (int i = 0; i < totalTime; i++) {
        // Find the process that arrives at this time
        for (int j = 0; j < MAX_PROC; j++) {
            if (processes[j].arrivalTime == currentTime) {
                queue[j] = processes[j].id;
            }
        }

        // Process the process that has completed its service time
        for (int j = 0; j < MAX_PROC; j++) {
            if (queue[j] != -1 && processes[j].serviceTime == 0) {
                processes[j].completionTime = currentTime;
                processes[j].waitingTime = currentTime - processes[j].arrivalTime;
                queue[j] = -1;
            }
        }

        // Increment the current time
        currentTime++;
    }
}

int main() {
    // Create an array of processes
    Process processes[MAX_PROC];

    // Populate the processes
    processes[0].id = 0;
    processes[0].arrivalTime = 0;
    processes[0].serviceTime = 5;

    processes[1].id = 1;
    processes[1].arrivalTime = 2;
    processes[1].serviceTime = 3;

    processes[2].id = 2;
    processes[2].arrivalTime = 4;
    processes[2].serviceTime = 4;

    processes[3].id = 3;
    processes[3].arrivalTime = 6;
    processes[3].serviceTime = 2;

    processes[4].id = 4;
    processes[4].arrivalTime = 8;
    processes[4].serviceTime = 3;

    // Schedule the processes
    schedule(processes);

    // Print the results
    for (int i = 0; i < MAX_PROC; i++) {
        printf("Process %d: Completion Time = %d, Waiting Time = %d\n", processes[i].id, processes[i].completionTime, processes[i].waitingTime);
    }

    return 0;
}