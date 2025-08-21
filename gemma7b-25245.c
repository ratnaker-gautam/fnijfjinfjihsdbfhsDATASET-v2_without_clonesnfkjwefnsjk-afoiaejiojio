//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_Quantum 3

typedef struct process {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
} process_t;

process_t processes[MAX_PROCESS];

void simulate_cpu(process_t* processes) {
    int i, j, current_time = 0, quantum = MAX_Quantum;

    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].remaining_time = processes[i].burst_time;
    }

    while (!processes[0].remaining_time) {
        for (j = 0; j < MAX_PROCESS; j++) {
            if (processes[j].remaining_time && processes[j].arrival_time <= current_time) {
                processes[j].remaining_time--;
                current_time++;
            }
        }

        quantum--;

        if (quantum == 0) {
            current_time++;
            quantum = MAX_Quantum;
        }
    }

    printf("Process completed:\n");
    for (i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Completion Time: %d\n", processes[i].id, current_time);
    }
}

int main() {
    processes[0].id = 1;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;

    processes[1].id = 2;
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;

    processes[2].id = 3;
    processes[2].arrival_time = 4;
    processes[2].burst_time = 3;

    processes[3].id = 4;
    processes[3].arrival_time = 6;
    processes[3].burst_time = 2;

    processes[4].id = 5;
    processes[4].arrival_time = 8;
    processes[4].burst_time = 1;

    simulate_cpu(processes);

    return 0;
}