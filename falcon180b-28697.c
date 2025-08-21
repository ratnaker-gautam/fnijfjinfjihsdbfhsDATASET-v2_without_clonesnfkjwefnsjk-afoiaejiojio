//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PRIORITY 20
#define MAX_TIME_SLICE 100

typedef struct {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process* processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % MAX_PRIORITY + 1;
        processes[i].burst_time = rand() % 1000 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

void print_processes(Process* processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("PID: %d, Priority: %d, Burst Time: %d\n", processes[i].pid, processes[i].priority, processes[i].burst_time);
    }
}

void execute_processes(Process* processes, int quantum) {
    int completed_processes = 0;
    int current_time = 0;

    while (completed_processes < MAX_PROCESSES) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time > 0) {
                if (current_time >= processes[i].turnaround_time) {
                    processes[i].burst_time--;
                    current_time++;
                } else {
                    current_time++;
                }
            } else {
                completed_processes++;
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    init_processes(processes);
    print_processes(processes);

    execute_processes(processes, MAX_TIME_SLICE);

    print_processes(processes);

    return 0;
}