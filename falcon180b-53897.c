//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_PRIORITY 100
#define MAX_TIME_QUANTUM 100

typedef struct {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int response_time;
    int time_quantum;
    int remaining_burst_time;
} Process;

void initialize_processes(Process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % MAX_PRIORITY + 1;
        processes[i].burst_time = rand() % MAX_TIME_QUANTUM + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].response_time = 0;
        processes[i].time_quantum = MAX_TIME_QUANTUM / (MAX_PROCESSES * processes[i].priority);
        processes[i].remaining_burst_time = processes[i].burst_time;
    }
}

void print_processes(Process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d: Priority %d, Burst Time %d, Waiting Time %d, Turnaround Time %d, Response Time %d, Time Quantum %d, Remaining Burst Time %d\n",
               processes[i].pid, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time, processes[i].response_time, processes[i].time_quantum, processes[i].remaining_burst_time);
    }
}

void execute_processes(Process *processes, int quantum) {
    int i, j;
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].remaining_burst_time > 0) {
            for (j = 0; j < quantum && processes[i].remaining_burst_time > 0; j++) {
                processes[i].remaining_burst_time--;
                processes[i].response_time += quantum;
            }
            if (processes[i].remaining_burst_time == 0) {
                processes[i].turnaround_time = processes[i].response_time - processes[i].waiting_time;
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    initialize_processes(processes);
    print_processes(processes);

    int quantum = MAX_TIME_QUANTUM;
    int completed_processes = 0;

    while (completed_processes < MAX_PROCESSES) {
        execute_processes(processes, quantum);
        print_processes(processes);

        completed_processes = 0;
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].remaining_burst_time == 0) {
                completed_processes++;
            }
        }

        if (completed_processes < MAX_PROCESSES) {
            quantum--;
        }
    }

    return 0;
}