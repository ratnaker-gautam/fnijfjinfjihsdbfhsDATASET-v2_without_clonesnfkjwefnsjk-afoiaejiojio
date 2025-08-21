//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_PRIORITY 10
#define MAX_WAIT_TIME 100

typedef struct process {
    int pid;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % MAX_PRIORITY + 1;
        processes[i].burst_time = rand() % MAX_WAIT_TIME + 1;
    }
}

int compare_priority(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void print_processes(Process *processes) {
    printf("PID\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    srand(time(NULL));
    Process processes[MAX_PROCESS];
    init_processes(processes);
    qsort(processes, MAX_PROCESS, sizeof(Process), compare_priority);

    int current_time = 0;
    int quantum = 2;
    int completed_processes = 0;

    while (completed_processes < MAX_PROCESS) {
        for (int i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].burst_time > current_time) {
                if (processes[i].burst_time - current_time <= quantum) {
                    current_time += processes[i].burst_time;
                    processes[i].waiting_time = 0;
                    processes[i].turnaround_time = current_time - processes[i].burst_time;
                    completed_processes++;
                } else {
                    current_time += quantum;
                    processes[i].waiting_time += quantum;
                }
            }
        }
    }

    print_processes(processes);

    return 0;
}