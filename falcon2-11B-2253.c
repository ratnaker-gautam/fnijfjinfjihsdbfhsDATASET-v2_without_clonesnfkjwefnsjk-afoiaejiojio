//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define NUM_PROCESSES 4
#define PROCESS_SIZE (sizeof(struct process))
#define NUM_TASKS 2

struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int cpu_time;
};

void display_processes(struct process* processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d, Arrival Time: %d, Burst Time: %d, CPU Time: %d\n",
               processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].cpu_time);
    }
}

void round_robin_scheduler(struct process* processes, int num_processes) {
    int total_burst_time = 0;
    int current_time = 0;
    int task_num = 0;

    for (int i = 0; i < num_processes; i++) {
        total_burst_time += processes[i].burst_time;
        while (total_burst_time > current_time) {
            if (task_num < NUM_TASKS) {
                task_num++;
            } else {
                task_num = 0;
            }
            current_time += (task_num + 1) * PROCESS_SIZE;
        }
        processes[i].cpu_time = current_time - processes[i].arrival_time;
    }
}

int main() {
    struct process processes[NUM_PROCESSES] = {
        {1, 10, 5, 0},
        {2, 20, 2, 0},
        {3, 30, 3, 0},
        {4, 40, 4, 0}
    };

    display_processes(processes, NUM_PROCESSES);
    round_robin_scheduler(processes, NUM_PROCESSES);

    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("PID: %d, Arrival Time: %d, Burst Time: %d, CPU Time: %d\n",
               processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].cpu_time);
    }

    return 0;
}