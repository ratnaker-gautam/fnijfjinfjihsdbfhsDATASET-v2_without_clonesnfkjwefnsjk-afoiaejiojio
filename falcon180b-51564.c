//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of processes
#define NUM_PROCESSES 5

// Define the maximum quantum time
#define MAX_QUANTUM 5

// Define the process states
#define NEW 0
#define READY 1
#define RUNNING 2
#define BLOCKED 3
#define TERMINATED 4

// Define the process structure
typedef struct {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int state;
} Process;

// Define the global variables
Process processes[NUM_PROCESSES];
int quantum = 0;

// Define the initialization function
void init() {
    int i;

    for (i = 0; i < NUM_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % 10 + 1;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].state = NEW;
    }
}

// Define the execution function
void execute() {
    int i;

    for (i = 0; i < NUM_PROCESSES; i++) {
        if (processes[i].state == NEW) {
            processes[i].state = READY;
        }
    }

    while (1) {
        for (i = 0; i < NUM_PROCESSES; i++) {
            if (processes[i].state == READY && processes[i].priority > 0) {
                processes[i].state = RUNNING;
                quantum++;
                printf("Process %d is executing with priority %d\n", processes[i].pid, processes[i].priority);

                if (quantum == MAX_QUANTUM) {
                    quantum = 0;
                }
            }
        }

        if (quantum == 0) {
            for (i = 0; i < NUM_PROCESSES; i++) {
                if (processes[i].state == RUNNING) {
                    processes[i].state = BLOCKED;
                    printf("Process %d is blocked\n", processes[i].pid);
                }
            }
        }
    }
}

// Define the termination function
void terminate() {
    int i;

    for (i = 0; i < NUM_PROCESSES; i++) {
        if (processes[i].state == TERMINATED) {
            printf("Process %d has terminated\n", processes[i].pid);
        }
    }
}

// Define the main function
int main() {
    int i;

    srand(time(NULL));
    init();
    execute();
    terminate();

    return 0;
}