//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int completion_time;
    int waiting_time;
};

void calculate_completion_time(struct process *process) {
    process->completion_time = process->arrival_time + process->burst_time;
}

void calculate_waiting_time(struct process *process) {
    process->waiting_time = process->arrival_time - process->completion_time;
}

void round_robin(struct process *processes) {
    int i = 0;
    for (i = 0; i < MAX_PROCESS; i++) {
        calculate_completion_time(&processes[i]);
    }
}

void first_come_first_serve(struct process *processes) {
    int i = 0;
    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].completion_time = processes[i].arrival_time + processes[i].burst_time;
    }
}

void shortest_job_first(struct process *processes) {
    int i = 0;
    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].completion_time = processes[i].arrival_time + processes[i].burst_time;
    }
}

int main() {
    struct process processes[MAX_PROCESS];

    // Create processes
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

    // Choose scheduling algorithm
    round_robin(processes);
    first_come_first_serve(processes);
    shortest_job_first(processes);

    // Print completion time and waiting time
    int i = 0;
    for (i = 0; i < MAX_PROCESS; i++) {
        printf("Process %d: Completion Time = %d, Waiting Time = %d\n", processes[i].id, processes[i].completion_time, processes[i].waiting_time);
    }

    return 0;
}