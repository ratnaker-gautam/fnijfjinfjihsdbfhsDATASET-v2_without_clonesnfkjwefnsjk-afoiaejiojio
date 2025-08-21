//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME_Quantum 10

struct process {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int status;
};

void schedule_processes(struct process processes[]) {
    int i, j, current_time = 0, quantum = 0, flag = 0;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].status = 0;
    }

    while (!flag) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].remaining_time > 0 && processes[i].status == 0) {
                processes[i].status = 1;
                quantum = processes[i].remaining_time;
                processes[i].remaining_time = processes[i].remaining_time - quantum;
                current_time++;
                printf("Process %d is running... (Time: %d)\n", processes[i].process_id, current_time);
            }
        }

        if (current_time >= processes[0].arrival_time) {
            flag = 1;
        }
    }

    printf("All processes have completed execution.\n");
}

int main() {
    struct process processes[MAX_PROCESSES] = {
        {1, 0, 5, 5, 0},
        {2, 2, 4, 4, 0},
        {3, 4, 3, 3, 0},
        {4, 6, 2, 2, 0},
        {5, 8, 1, 1, 0}
    };

    schedule_processes(processes);

    return 0;
}