//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_TIME_QUANTUM 5

struct process {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void execute_processes(struct process processes[], int n) {
    int completed_processes = 0;
    int current_time = 0;
    int quantum = 0;
    int time_slice = 0;
    int current_process = 0;
    int i;

    while (completed_processes < n) {
        if (processes[current_process].burst_time > MAX_TIME_QUANTUM) {
            processes[current_process].burst_time -= MAX_TIME_QUANTUM;
            for (i = 0; i < n; i++) {
                if (i!= current_process && processes[i].waiting_time > 0) {
                    processes[i].waiting_time -= MAX_TIME_QUANTUM;
                }
            }
            current_time += MAX_TIME_QUANTUM;
        } else {
            processes[current_process].burst_time = 0;
            for (i = 0; i < n; i++) {
                if (i!= current_process && processes[i].waiting_time > 0) {
                    processes[i].waiting_time -= processes[current_process].burst_time;
                }
            }
            current_time += processes[current_process].burst_time;
        }

        completed_processes++;
        current_process = (current_process + 1) % n;
    }
}

void round_robin(struct process processes[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    execute_processes(processes, n);

    for (i = 0; i < n; i++) {
        printf("Process %d:\n", processes[i].pid);
        printf("Burst Time: %d\n", processes[i].burst_time);
        printf("Waiting Time: %d\n", processes[i].waiting_time);
        printf("Turnaround Time: %d\n", processes[i].turnaround_time);
        printf("\n");
    }
}

int main() {
    struct process processes[MAX_PROCESS];
    int i, j;

    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        processes[i].burst_time = rand() % 101;
    }

    round_robin(processes, MAX_PROCESS);

    return 0;
}