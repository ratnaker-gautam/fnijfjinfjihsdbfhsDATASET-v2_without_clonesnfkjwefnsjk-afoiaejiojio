//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int complete_time;
} Process;

void init_processes(Process *processes) {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].burst_time = rand() % 10 + 1;
    }
}

void print_processes(Process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("PID %d: Burst Time %d\n", processes[i].pid, processes[i].burst_time);
    }
}

void execute_processes(Process *processes) {
    int i, j, current_time = 0, completed_processes = 0;
    while (completed_processes < MAX_PROCESSES) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time > current_time) {
                current_time += processes[i].burst_time;
                processes[i].waiting_time += current_time - processes[i].burst_time;
                processes[i].turnaround_time += current_time - processes[i].burst_time - processes[i].waiting_time;
                processes[i].complete_time = current_time;
                completed_processes++;
            }
        }
        current_time++;
    }
}

void print_results(Process *processes) {
    int i;
    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnaround Time\tCompletion Time\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time, processes[i].complete_time);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    init_processes(processes);
    print_processes(processes);
    execute_processes(processes);
    print_results(processes);
    return 0;
}