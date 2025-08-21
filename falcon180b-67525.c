//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 80
#define MAX_PRIORITY 10

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i;
        processes[i].priority = 0;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_priority(const void *a, const void *b) {
    const Process *process_a = (const Process *)a;
    const Process *process_b = (const Process *)b;

    if (process_a->priority > process_b->priority) {
        return -1;
    } else if (process_a->priority < process_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

void print_processes(Process *processes) {
    printf("PID\tName\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t%s\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

void sort_processes(Process *processes) {
    qsort(processes, MAX_PROCESSES, sizeof(Process), compare_priority);
}

int main() {
    Process processes[MAX_PROCESSES];
    init_processes(processes);
    sort_processes(processes);
    print_processes(processes);

    return 0;
}