//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_Quantum 10

struct process {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completedTime;
};

void schedule(struct process processes[]) {
    int i, j, currentProcess = 0, time = 0, quantum = MAX_Quantum;

    processes[currentProcess].remainingTime = processes[currentProcess].burstTime;

    while (!processes[MAX_PROCESS - 1].completedTime) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].arrivalTime <= time && processes[i].remainingTime > 0) {
                if (processes[i].id != currentProcess) {
                    processes[i].remainingTime--;
                }
            }
        }

        time++;

        if (processes[currentProcess].remainingTime == 0) {
            processes[currentProcess].completedTime = time;
            currentProcess++;
        }

        if (quantum-- == 0) {
            time++;
            quantum = MAX_Quantum;
        }
    }
}

int main() {
    struct process processes[MAX_PROCESS] = {
        {1, 0, 5, 5, 0},
        {2, 1, 4, 4, 0},
        {3, 2, 3, 3, 0},
        {4, 3, 2, 2, 0},
        {5, 4, 1, 1, 0}
    };

    schedule(processes);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Completion Time: %d\n", processes[i].id, processes[i].completedTime);
    }

    return 0;
}