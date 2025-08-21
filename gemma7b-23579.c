//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSORS 8
#define MAX_SCHEDULE_SIZE 10

typedef struct Process {
    int pid;
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_SCHEDULE_SIZE];

void schedule_process(Process* process) {
    // Calculate the process's waiting time and turnaround time
    process->waiting_time = process->cpu_burst * MAX_PROCESSORS - process->cpu_burst;
    process->turnaround_time = process->waiting_time + process->cpu_burst;

    // Print the process's information
    printf("Process ID: %d\n", process->pid);
    printf("CPU Burst: %d\n", process->cpu_burst);
    printf("Waiting Time: %d\n", process->waiting_time);
    printf("Turnaround Time: %d\n", process->turnaround_time);
    printf("\n");
}

int main() {
    // Create a list of processes
    processes[0].pid = 1;
    processes[0].cpu_burst = 5;

    processes[1].pid = 2;
    processes[1].cpu_burst = 3;

    processes[2].pid = 3;
    processes[2].cpu_burst = 8;

    processes[3].pid = 4;
    processes[3].cpu_burst = 4;

    // Schedule each process
    for (int i = 0; i < MAX_SCHEDULE_SIZE; i++) {
        schedule_process(&processes[i]);
    }

    return 0;
}