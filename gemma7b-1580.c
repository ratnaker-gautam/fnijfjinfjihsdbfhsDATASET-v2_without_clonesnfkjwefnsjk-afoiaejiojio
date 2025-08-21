//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void schedule(struct process *processes) {
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
                processes[i].waiting_time++;
                processes[i].burst_time--;
                current_time++;

                if (processes[i].burst_time == 0) {
                    completed = 1;
                    processes[i].turnaround_time = current_time - processes[i].arrival_time;
                }
            }
        }

        current_time++;
    }
}

int main() {
    struct process processes[MAX_PROCESS];

    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
    }

    schedule(processes);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process %d: Arrival Time %d, Burst Time %d, Waiting Time %d, Turnaround Time %d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}