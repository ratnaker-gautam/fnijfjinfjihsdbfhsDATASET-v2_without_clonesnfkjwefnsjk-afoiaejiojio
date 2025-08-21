//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME 10

struct Process {
    int id;
    int arrivalTime;
    int executionTime;
    int completionTime;
    int waitingTime;
    int turnAroundTime;
};

void simulate() {
    int i, j, k, processes = 0, time = 0, completed = 0;
    struct Process processesArray[MAX_PROCESSES];

    // Create processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        processesArray[i].id = i + 1;
        processesArray[i].arrivalTime = rand() % MAX_TIME;
        processesArray[i].executionTime = rand() % MAX_TIME;
    }

    // Simulate time
    while (!completed) {
        // Find the process with the smallest arrival time that has not started
        int minArrivalTime = MAX_TIME;
        int minArrivalProcess = -1;
        for (i = 0; i < processes; i++) {
            if (processesArray[i].arrivalTime < minArrivalTime && processesArray[i].completionTime == 0) {
                minArrivalTime = processesArray[i].arrivalTime;
                minArrivalProcess = i;
            }
        }

        // If a process has arrived, start it
        if (minArrivalProcess != -1) {
            processesArray[minArrivalProcess].completionTime = time + processesArray[minArrivalProcess].executionTime;
            processesArray[minArrivalProcess].waitingTime = time - processesArray[minArrivalProcess].arrivalTime;
            processesArray[minArrivalProcess].turnAroundTime = processesArray[minArrivalProcess].waitingTime + processesArray[minArrivalProcess].executionTime;
            completed++;
        }

        // Increment time
        time++;
    }

    // Print results
    for (i = 0; i < processes; i++) {
        printf("Process ID: %d\n", processesArray[i].id);
        printf("Arrival Time: %d\n", processesArray[i].arrivalTime);
        printf("Execution Time: %d\n", processesArray[i].executionTime);
        printf("Completion Time: %d\n", processesArray[i].completionTime);
        printf("Waiting Time: %d\n", processesArray[i].waitingTime);
        printf("Turnaround Time: %d\n", processesArray[i].turnAroundTime);
        printf("\n");
    }
}

int main() {
    simulate();
    return 0;
}