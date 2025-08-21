//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct Process {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void schedule(Process processes[]) {
    int i, j, current_time = 0, quantum = 5;
    processes[0].waiting_time = 0;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].turnaround_time = processes[i].arrival_time + processes[i].burst_time;
    }

    while (current_time < processes[0].turnaround_time) {
        for (j = 0; j < MAX_PROCESSES; j++) {
            if (processes[j].arrival_time <= current_time && processes[j].burst_time > 0) {
                processes[j].waiting_time++;
                processes[j].burst_time--;
                current_time++;
            }
        }

        if (current_time % quantum == 0) {
            printf("Time: %d\n", current_time);
            for (j = 0; j < MAX_PROCESSES; j++) {
                printf("Process %d: Waiting Time = %d, Turnaround Time = %d\n", processes[j].id, processes[j].waiting_time, processes[j].turnaround_time);
            }
        }
    }

    printf("Time: %d\n", current_time);
    for (j = 0; j < MAX_PROCESSES; j++) {
        printf("Process %d: Waiting Time = %d, Turnaround Time = %d\n", processes[j].id, processes[j].waiting_time, processes[j].turnaround_time);
    }
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {1, 0, 8, 0, 0},
        {2, 2, 6, 0, 0},
        {3, 4, 10, 0, 0},
        {4, 6, 7, 0, 0},
        {5, 8, 5, 0, 0}
    };

    schedule(processes);

    return 0;
}