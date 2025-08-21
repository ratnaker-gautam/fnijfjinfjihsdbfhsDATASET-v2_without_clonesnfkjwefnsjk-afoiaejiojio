//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_SCHEDULE_SIZE 5

typedef struct Process {
    int pid;
    char name[20];
    int state;
    int priority;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
} Process;

Process processes[MAX_PROCESSES];

void schedule() {
    int i = 0;
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state == 0) {
            processes[i].state = 1;
            printf("Process %d (%s) is being scheduled...\n", processes[i].pid, processes[i].name);
            sleep(processes[i].burstTime);
            processes[i].state = 2;
            printf("Process %d (%s) has completed.\n", processes[i].pid, processes[i].name);
        }
    }
}

int main() {
    int i = 0;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        sprintf(processes[i].name, "Process %d", processes[i].pid);
        processes[i].state = 0;
        processes[i].priority = rand() % MAX_SCHEDULE_SIZE;
        processes[i].burstTime = rand() % 5 + 1;
        processes[i].waitingTime = 0;
        processes[i].turnaroundTime = 0;
    }

    while (1) {
        schedule();
        sleep(1);
    }

    return 0;
}