//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 5

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
};

void schedule_processes(struct process processes[]) {
    int i = 0;
    int quantum = 0;
    int current_process = -1;

    // Round robin scheduling
    while (i < MAX_PROCESSES) {
        // If the current process has completed its burst time,
        // move it to the completed processes list
        if (processes[i].burst_time == 0) {
            processes[i].waiting_time = quantum;
            processes[i].turn_around_time = quantum - processes[i].arrival_time;
            current_process = -1;
        }

        // If the current process has not completed its burst time,
        // increment its burst time and update the quantum
        else {
            processes[i].burst_time--;
            quantum++;
        }

        // If the current process is not yet started,
        // start it and update the current process
        if (current_process == -1) {
            current_process = i;
        }

        i++;
    }
}

int main() {
    struct process processes[MAX_PROCESSES];

    // Create some processes
    processes[0].id = 0;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;

    processes[1].id = 1;
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;

    processes[2].id = 2;
    processes[2].arrival_time = 3;
    processes[2].burst_time = 3;

    processes[3].id = 3;
    processes[3].arrival_time = 4;
    processes[3].burst_time = 2;

    processes[4].id = 4;
    processes[4].arrival_time = 5;
    processes[4].burst_time = 1;

    // Schedule the processes
    schedule_processes(processes);

    // Print the results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}