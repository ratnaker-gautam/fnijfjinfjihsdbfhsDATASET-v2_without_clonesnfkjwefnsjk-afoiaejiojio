//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NPROCS 10
#define MAX_PROCS 20
#define MAX_PRIORITY 10
#define MIN_PRIORITY 1
#define TIME_QUANTUM 5

struct process {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int start_time;
    int completion_time;
    int status;
};

void init_processes(struct process *processes) {
    int i;
    for (i = 0; i < NPROCS; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = (i + 1) * 2;
        processes[i].burst_time = rand() % 100 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].start_time = 0;
        processes[i].completion_time = 0;
        processes[i].status = 0;
    }
}

void print_processes(struct process *processes) {
    int i;
    for (i = 0; i < NPROCS; i++) {
        printf("PID: %d, Priority: %d, Burst Time: %d\n", processes[i].pid, processes[i].priority, processes[i].burst_time);
    }
}

void sort_processes(struct process *processes) {
    int i, j;
    struct process temp;
    for (i = 0; i < NPROCS - 1; i++) {
        for (j = i + 1; j < NPROCS; j++) {
            if (processes[i].burst_time > processes[j].burst_time) {
                temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void execute_process(struct process *processes, int quantum) {
    int i;
    for (i = 0; i < NPROCS; i++) {
        if (processes[i].status == 0) {
            if (processes[i].burst_time <= quantum) {
                processes[i].completion_time = processes[i].start_time + processes[i].burst_time;
                processes[i].status = 1;
            } else {
                processes[i].burst_time -= quantum;
                processes[i].start_time += quantum;
            }
        }
    }
}

void round_robin(struct process *processes) {
    int i, quantum = TIME_QUANTUM;
    while (1) {
        sort_processes(processes);
        execute_process(processes, quantum);
        print_processes(processes);
        for (i = 0; i < NPROCS; i++) {
            if (processes[i].status == 1) {
                processes[i].status = 0;
                break;
            }
        }
        if (i == NPROCS) {
            break;
        }
    }
}

int main() {
    struct process processes[MAX_PROCS];
    init_processes(processes);
    printf("Initial Process Table:\n");
    print_processes(processes);
    round_robin(processes);
    return 0;
}