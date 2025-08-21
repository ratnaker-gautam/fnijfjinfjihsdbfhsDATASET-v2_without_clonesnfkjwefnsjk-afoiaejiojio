//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PROCESSES 100
#define MAX_PRIORITY 10
#define MAX_NAME_LEN 50

typedef struct {
    int id;
    int priority;
    char name[MAX_NAME_LEN];
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int start_time;
    int end_time;
    int cpu_time;
} process;

void initialize_processes(process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i;
        processes[i].priority = rand() % MAX_PRIORITY;
        sprintf(processes[i].name, "Process %d", i);
        processes[i].burst_time = rand() % 100;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].start_time = 0;
        processes[i].end_time = 0;
        processes[i].cpu_time = 0;
    }
}

int compare_processes(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return (p1->priority - p2->priority);
}

void print_processes(process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d %d %s %d %d %d %d %d\n", processes[i].id, processes[i].priority, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time, processes[i].start_time, processes[i].end_time);
    }
}

int main() {
    srand(time(NULL));
    process processes[MAX_PROCESSES];
    initialize_processes(processes);
    qsort(processes, MAX_PROCESSES, sizeof(process), compare_processes);
    print_processes(processes);
    return 0;
}