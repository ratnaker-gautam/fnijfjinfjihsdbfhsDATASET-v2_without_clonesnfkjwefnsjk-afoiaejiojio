//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME_Quantum 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int execution_time;
    int remaining_time;
} Process;

Process processes[MAX_PROCESSES];

void schedule() {
    int i, j, current_time = 0, completed = 0;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].remaining_time = processes[i].execution_time;
    }

    while (!completed) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].remaining_time > 0 && processes[i].arrival_time <= current_time) {
                processes[i].remaining_time--;
                current_time++;

                if (processes[i].remaining_time == 0) {
                    completed = 1;
                    printf("Process %d completed.\n", processes[i].process_id);
                }
            }
        }

        current_time++;
    }
}

int main() {
    int i;

    // Initialize processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_TIME_Quantum;
        processes[i].execution_time = rand() % MAX_TIME_Quantum;
        processes[i].remaining_time = processes[i].execution_time;
    }

    // Schedule processes
    schedule();

    return 0;
}