//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct Process {
    int id;
    int arrivalTime;
    int serviceTime;
    int completionTime;
    int waitingTime;
    int turnAroundTime;
};

void calculateProcessCompletionTime(struct Process *process) {
    process->completionTime = process->arrivalTime + process->serviceTime;
}

void calculateWaitingTime(struct Process *process) {
    process->waitingTime = process->arrivalTime - process->completionTime;
}

void calculateTurnAroundTime(struct Process *process) {
    process->turnAroundTime = process->completionTime - process->arrivalTime;
}

int main() {
    struct Process processes[MAX_PROCESS];

    // Create processes
    processes[0] = (struct Process){1, 0, 5, 0, 0, 0};
    processes[1] = (struct Process){2, 2, 4, 0, 0, 0};
    processes[2] = (struct Process){3, 3, 3, 0, 0, 0};
    processes[3] = (struct Process){4, 4, 2, 0, 0, 0};
    processes[4] = (struct Process){5, 5, 1, 0, 0, 0};

    // Calculate process completion time
    for (int i = 0; i < MAX_PROCESS; i++) {
        calculateProcessCompletionTime(&processes[i]);
    }

    // Calculate waiting time
    for (int i = 0; i < MAX_PROCESS; i++) {
        calculateWaitingTime(&processes[i]);
    }

    // Calculate turn-around time
    for (int i = 0; i < MAX_PROCESS; i++) {
        calculateTurnAroundTime(&processes[i]);
    }

    // Print results
    printf("Process ID\tArrival Time\tService Time\tCompletion Time\tWaiting Time\tTurn-around Time\n");
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", processes[i].id, processes[i].arrivalTime, processes[i].serviceTime, processes[i].completionTime, processes[i].waitingTime, processes[i].turnAroundTime);
    }

    return 0;
}