//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process_t;

void simulate_cpu_scheduling(process_t processes[]) {
    int i, j, completed = 0, current_process = 0, time_quantum = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].burst_time > 0 && processes[i].id == current_process) {
                processes[i].waiting_time++;
                processes[i].burst_time--;
                time_quantum++;
            }
        }

        if (time_quantum == 0) {
            completed = 1;
        } else {
            current_process = (current_process + 1) % MAX_PROCESS;
            time_quantum = 0;
        }
    }

    for (i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].id, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    process_t processes[MAX_PROCESS] = {
        {1, 5, 0, 0},
        {2, 4, 0, 0},
        {3, 3, 0, 0},
        {4, 2, 0, 0},
        {5, 1, 0, 0}
    };

    simulate_cpu_scheduling(processes);

    return 0;
}