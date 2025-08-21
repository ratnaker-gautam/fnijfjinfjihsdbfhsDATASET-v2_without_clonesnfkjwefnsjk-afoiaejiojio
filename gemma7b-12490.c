//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROC 5

typedef struct process {
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turn_around_time;
} process;

void calculate_waiting_time(process *p) {
    p->waiting_time = 0;
    for (int i = 0; i < p->pid; i++) {
        p->waiting_time += p->burst_time;
    }
}

void calculate_turn_around_time(process *p) {
    p->turn_around_time = p->burst_time + p->waiting_time;
}

void schedule(process *p) {
    printf("Process %d: ", p->pid);
    printf("Name: %s, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", p->name, p->burst_time, p->waiting_time, p->turn_around_time);
}

int main() {
    process processes[MAX_PROC];
    for (int i = 0; i < MAX_PROC; i++) {
        processes[i].pid = i + 1;
        sprintf(processes[i].name, "Process %d", processes[i].pid);
        processes[i].burst_time = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].turn_around_time = 0;
    }

    calculate_waiting_time(processes);
    calculate_turn_around_time(processes);

    printf("Process Scheduling Algorithm\n");
    for (int i = 0; i < MAX_PROC; i++) {
        schedule(&processes[i]);
    }

    return 0;
}