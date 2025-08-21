//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} process;

process processes[MAX_PROCESS];

void schedule(int quantum) {
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESS && processes[i].arrival_time <= current_time; i++) {
            processes[i].waiting_time--;
            if (processes[i].waiting_time == 0) {
                processes[i].turn_around_time = current_time + processes[i].burst_time;
                completed++;
            }
        }

        current_time++;

        if (quantum > 0) {
            current_time++;
        }
    }
}

int main() {
    int i, quantum = 2;

    // Initialize processes
    processes[0].process_id = 0;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;

    processes[1].process_id = 1;
    processes[1].arrival_time = 2;
    processes[1].burst_time = 3;

    processes[2].process_id = 2;
    processes[2].arrival_time = 4;
    processes[2].burst_time = 2;

    processes[3].process_id = 3;
    processes[3].arrival_time = 6;
    processes[3].burst_time = 4;

    processes[4].process_id = 4;
    processes[4].arrival_time = 8;
    processes[4].burst_time = 3;

    // Schedule processes
    schedule(quantum);

    // Print results
    for (i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}