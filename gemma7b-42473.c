//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

struct Process {
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
    int status;
};

void calculate_waiting_time(struct Process *process) {
    process->waiting_time = process->cpu_burst + process->status - 1;
}

void calculate_turnaround_time(struct Process *process) {
    process->turnaround_time = process->waiting_time + process->cpu_burst;
}

void simulate_cpu_scheduling(struct Process processes[]) {
    int i = 0;
    int quantum = 5;
    time_t start_time = time(NULL);
    processes[i].status = 1;

    while (processes[i].status) {
        time_t end_time = time(NULL);
        int time_spent = end_time - start_time;
        if (time_spent >= quantum) {
            processes[i].status = 0;
            calculate_waiting_time(&processes[i]);
            calculate_turnaround_time(&processes[i]);
            printf("Process %d completed.\n", processes[i].pid);
            i++;
            if (i >= MAX_PROCESS - 1) {
                i = 0;
            }
            processes[i].status = 1;
            start_time = time(NULL);
        } else {
            printf("Process %d is running.\n", processes[i].pid);
            sleep(1);
        }
    }
}

int main() {
    struct Process processes[MAX_PROCESS];
    int i;

    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].cpu_burst = rand() % 10 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].status = 0;
    }

    simulate_cpu_scheduling(processes);

    return 0;
}