//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct process {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
} process_t;

void roundrobin(process_t processes[], int num_processes) {
    int current_time = 0;
    int quantum = 5;
    int i = 0;

    processes[i].remaining_time = processes[i].burst_time;

    while (!processes[num_processes - 1].remaining_time) {
        for (i = 0; i < num_processes; i++) {
            if (processes[i].remaining_time && processes[i].arrival_time <= current_time) {
                processes[i].remaining_time--;
                current_time++;
            }
        }

        if (current_time % quantum == 0) {
            current_time++;
        }
    }
}

int main() {
    process_t processes[MAX_PROCESS] = {
        {1, 0, 8, 8},
        {2, 2, 4, 4},
        {3, 4, 6, 6},
        {4, 6, 2, 2},
        {5, 8, 10, 10}
    };

    roundrobin(processes, MAX_PROCESS);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process %d completed at time %d\n", processes[i].id, processes[i].arrival_time + processes[i].burst_time);
    }

    return 0;
}