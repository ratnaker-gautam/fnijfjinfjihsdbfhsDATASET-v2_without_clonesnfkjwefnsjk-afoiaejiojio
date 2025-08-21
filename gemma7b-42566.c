//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 5

typedef struct process {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;

process processes[MAX_PROCESSES];

void calculate_waiting_time(int i) {
    processes[i].waiting_time = 0;
    for (int j = 0; j < i; j++) {
        processes[i].waiting_time += processes[j].burst_time;
    }
}

void calculate_turnaround_time(int i) {
    processes[i].turnaround_time = processes[i].burst_time + processes[i].waiting_time;
}

void schedule() {
    int i = 0;
    processes[i].burst_time = 10;
    processes[i].pid = 1;

    i++;
    processes[i].burst_time = 5;
    processes[i].pid = 2;

    i++;
    processes[i].burst_time = 15;
    processes[i].pid = 3;

    i++;
    processes[i].burst_time = 8;
    processes[i].pid = 4;

    i++;
    processes[i].burst_time = 2;
    processes[i].pid = 5;

    calculate_waiting_time(MAX_PROCESSES - 1);
    calculate_turnaround_time(MAX_PROCESSES - 1);

    printf("Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    schedule();

    return 0;
}