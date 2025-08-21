//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process {
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
} Process;

void calculate_waiting_time(Process *process) {
    process->waiting_time = process->cpu_burst - 1;
}

void calculate_turnaround_time(Process *process) {
    process->turnaround_time = process->waiting_time + process->cpu_burst;
}

void simulate_cpu(Process *process) {
    time_t start_time = time(NULL);
    time_t end_time = start_time + process->cpu_burst;
    while (time(NULL) < end_time) {
        // Simulate CPU activity
    }
    process->waiting_time--;
}

int main() {
    Process processes[MAX_PROCESS];
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].cpu_burst = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    for (int i = 0; i < MAX_PROCESS; i++) {
        calculate_waiting_time(&processes[i]);
        calculate_turnaround_time(&processes[i]);
    }

    printf("Process ID\tName\tCPU Burst\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].cpu_burst, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}