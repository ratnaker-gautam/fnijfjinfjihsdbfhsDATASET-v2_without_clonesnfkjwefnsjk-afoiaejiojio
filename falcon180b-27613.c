//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    char name[MAX_PROCESS_NAME_LENGTH];
} Process;

void initialize_processes(Process* processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % 100;
        processes[i].burst_time = rand() % 100;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        sprintf(processes[i].name, "Process %d", i + 1);
    }
}

void print_processes(Process* processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d. %s: PID = %d, Priority = %d, Burst Time = %d\n", i + 1, processes[i].name, processes[i].pid, processes[i].priority, processes[i].burst_time);
    }
}

void execute_processes(Process* processes, int quantum) {
    int i, j;
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].burst_time > 0) {
            processes[i].burst_time -= quantum;
            if (processes[i].burst_time == 0) {
                printf("%s has completed execution.\n", processes[i].name);
                processes[i].burst_time = 0;
            }
        } else {
            for (j = i + 1; j < MAX_PROCESSES; j++) {
                if (processes[j].burst_time > 0) {
                    processes[j - 1] = processes[j];
                    processes[j].waiting_time += quantum;
                }
            }
            i--;
        }
    }
}

void round_robin_scheduling(Process* processes, int quantum) {
    int i, j, completed_processes = 0;
    while (completed_processes < MAX_PROCESSES) {
        execute_processes(processes, quantum);
        completed_processes = 0;
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time == 0) {
                completed_processes++;
            }
        }
    }
}

void main() {
    Process processes[MAX_PROCESSES];
    initialize_processes(processes);
    print_processes(processes);
    int quantum = 2;
    printf("Quantum = %d\n", quantum);
    round_robin_scheduling(processes, quantum);
}