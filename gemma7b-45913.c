//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process {
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_cpu_scheduling(Process processes[]) {
    int quantum = 5;
    int time_slice = 0;
    int completed = 0;

    while (!completed) {
        for (int i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].burst_time > 0) {
                processes[i].waiting_time++;
                processes[i].burst_time--;

                if (processes[i].burst_time == 0) {
                    completed = 1;
                    processes[i].turnaround_time = time_slice + processes[i].waiting_time;
                }
            }
        }

        time_slice++;
    }
}

int main() {
    Process processes[MAX_PROCESS];

    // Create processes
    processes[0].pid = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].burst_time = 8;

    processes[1].pid = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].burst_time = 10;

    processes[2].pid = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].burst_time = 6;

    processes[3].pid = 4;
    strcpy(processes[3].name, "Process D");
    processes[3].burst_time = 4;

    processes[4].pid = 5;
    strcpy(processes[4].name, "Process E");
    processes[4].burst_time = 2;

    // Simulate CPU scheduling
    simulate_cpu_scheduling(processes);

    // Print results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("%d. %s: Waiting Time = %d, Turnaround Time = %d\n", processes[i].pid, processes[i].name, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}