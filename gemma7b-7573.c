//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME_SLICE 10

struct process {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int status;
};

void schedule_processes(struct process processes[]) {
    int i, j, time_slice = 0, current_process = -1;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].status = 0;
    }

    while (time_slice < MAX_TIME_SLICE) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].remaining_time > 0 && processes[i].status == 0) {
                current_process = i;
                processes[current_process].status = 1;
                processes[current_process].remaining_time--;
            }
        }

        time_slice++;
    }

    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Completion Time: %d\n", processes[i].process_id, time_slice - processes[i].arrival_time);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];

    // Create processes
    processes[0].process_id = 1;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;

    processes[1].process_id = 2;
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;

    processes[2].process_id = 3;
    processes[2].arrival_time = 4;
    processes[2].burst_time = 3;

    processes[3].process_id = 4;
    processes[3].arrival_time = 6;
    processes[3].burst_time = 2;

    processes[4].process_id = 5;
    processes[4].arrival_time = 8;
    processes[4].burst_time = 1;

    schedule_processes(processes);

    return 0;
}