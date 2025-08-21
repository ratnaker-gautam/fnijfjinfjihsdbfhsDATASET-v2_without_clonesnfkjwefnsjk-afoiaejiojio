//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_TIME_Quantum 5

typedef struct Process {
    char name[20];
    int arrivalTime;
    int serviceTime;
    int remainingTime;
    int state;
} Process;

void schedule(Process *processes) {
    int i, j, currentProcess = -1, timeQuantum = 0;
    processes[0].remainingTime = processes[0].serviceTime;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].state = 0;
    }

    while (!processes[MAX_PROCESSES - 1].state) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].remainingTime > 0 && processes[i].state == 0) {
                currentProcess = i;
                processes[currentProcess].state = 1;
                timeQuantum = processes[currentProcess].remainingTime;
                processes[currentProcess].remainingTime = 0;
                break;
            }
        }

        if (currentProcess != -1) {
            timeQuantum--;
            processes[currentProcess].remainingTime = timeQuantum;
        }

        if (timeQuantum == 0) {
            processes[currentProcess].state = 0;
        }

        timeQuantum++;
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int i;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].arrivalTime = rand() % MAX_TIME_Quantum;
        processes[i].serviceTime = rand() % MAX_TIME_Quantum;
        processes[i].remainingTime = processes[i].serviceTime;
    }

    schedule(processes);

    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%s completed at time %d\n", processes[i].name, processes[i].arrivalTime + processes[i].serviceTime);
    }

    return 0;
}