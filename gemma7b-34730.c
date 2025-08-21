//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PROCESSORS 4
#define MAX_TIME 100

typedef struct Process {
    int id;
    int arrivalTime;
    int executionTime;
    int completionTime;
} Process;

Process processes[MAX_TIME];

void schedule() {
    int i, j, currentTime = 0, completed = 0;

    for (i = 0; i < MAX_TIME; i++) {
        for (j = 0; j < NUM_PROCESSORS; j++) {
            if (processes[j].arrivalTime <= currentTime && processes[j].executionTime > 0) {
                processes[j].completionTime = currentTime + processes[j].executionTime;
                completed++;
            }
        }

        if (completed == NUM_PROCESSORS) {
            return;
        }

        currentTime++;
    }

    return;
}

int main() {
    int i, time = 0;

    for (i = 0; i < MAX_TIME; i++) {
        processes[i].id = i;
        processes[i].arrivalTime = rand() % MAX_TIME;
        processes[i].executionTime = rand() % MAX_TIME;
    }

    schedule();

    for (i = 0; i < MAX_TIME; i++) {
        printf("Process %d completed at time %d\n", processes[i].id, processes[i].completionTime);
    }

    return 0;
}