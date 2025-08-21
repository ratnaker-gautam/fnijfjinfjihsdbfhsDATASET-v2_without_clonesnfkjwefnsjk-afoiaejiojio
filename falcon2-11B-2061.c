//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PRIORITIES 5
#define NUM_PROCESSES 10

typedef struct {
    int pid;
    int priority;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int state;
} process_t;

process_t processes[NUM_PROCESSES];
int priorities[MAX_PRIORITIES];

void init_processes(void) {
    srand(time(NULL));

    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].pid = i;
        processes[i].priority = rand() % MAX_PRIORITIES;
        processes[i].arrivalTime = rand() % 100;
        processes[i].burstTime = rand() % 100;
        processes[i].remainingTime = processes[i].burstTime;
        processes[i].state = 1; // ready
    }
}

void update_processes(void) {
    int i, j, k;

    for (i = 0; i < NUM_PROCESSES; i++) {
        if (processes[i].state == 1) {
            for (j = 0; j < MAX_PRIORITIES; j++) {
                if (processes[i].priority == priorities[j]) {
                    for (k = 0; k < NUM_PROCESSES; k++) {
                        if (processes[k].priority == j) {
                            if (processes[i].arrivalTime < processes[k].arrivalTime) {
                                break;
                            }
                        }
                    }
                    if (k == NUM_PROCESSES) {
                        printf("Process %d of priority %d is being switched to ready state.\n", i, j);
                        processes[i].state = 0;
                    }
                }
            }
        }
    }
}

int main(void) {
    init_processes();
    int i;

    for (i = 0; i < NUM_PROCESSES; i++) {
        if (processes[i].state == 1) {
            processes[i].remainingTime -= 1;
            if (processes[i].remainingTime <= 0) {
                processes[i].remainingTime = processes[i].burstTime;
                update_processes();
            }
        }
    }

    for (i = 0; i < NUM_PROCESSES; i++) {
        if (processes[i].state == 1) {
            printf("Process %d of priority %d has a remaining time of %d.\n", i, processes[i].priority, processes[i].remainingTime);
        }
    }

    return 0;
}