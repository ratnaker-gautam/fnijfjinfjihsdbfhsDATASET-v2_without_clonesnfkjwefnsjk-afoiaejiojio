//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 10

struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_waiting_time(struct process *processes) {
    processes->waiting_time = processes->arrival_time - processes->burst_time;
}

void calculate_turn_around_time(struct process *processes) {
    processes->turn_around_time = processes->waiting_time + processes->burst_time;
}

void schedule(struct process *processes) {
    int i = 0;
    int quantum = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].arrival_time <= quantum && processes[i].burst_time > 0) {
                processes[i].burst_time--;
                quantum++;

                if (processes[i].burst_time == 0) {
                    completed = 1;
                }
            }
        }

        quantum++;
    }
}

int main() {
    struct process processes[MAX_PROCESS];

    // Create processes
    processes[0].pid = 1;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;

    processes[1].pid = 2;
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;

    processes[2].pid = 3;
    processes[2].arrival_time = 4;
    processes[2].burst_time = 3;

    // Calculate waiting time and turn around time
    calculate_waiting_time(processes);
    calculate_turn_around_time(processes);

    // Schedule processes
    schedule(processes);

    // Print results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turn Around Time: %d\n", processes[i].pid, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}