//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
    int status;
};

void simulate_cpu_scheduling(struct process processes[]) {
    int i = 0;
    int quantum = 0;
    int current_process = -1;

    // Calculate the total time of the simulation
    int total_time = processes[0].arrival_time + processes[0].burst_time;

    // Simulate the time for each process
    while (i < MAX_PROCESS) {
        processes[i].waiting_time++;

        // If the process is ready to be executed
        if (processes[i].arrival_time <= quantum && processes[i].status == 0) {
            current_process = i;
            processes[i].status = 1;
            quantum = processes[i].burst_time;
        }

        // If the quantum is finished
        if (quantum == 0) {
            processes[current_process].status = 2;
            processes[current_process].turn_around_time = processes[current_process].waiting_time + processes[current_process].burst_time;

            // Calculate the next process to be executed
            i++;
            current_process = -1;
            quantum = processes[i].arrival_time;
        }

        // Increment the quantum
        quantum++;
    }
}

int main() {
    struct process processes[MAX_PROCESS];

    // Create the processes
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
        processes[i].waiting_time = 0;
        processes[i].turn_around_time = 0;
        processes[i].status = 0;
    }

    // Simulate the CPU scheduling algorithm
    simulate_cpu_scheduling(processes);

    // Print the results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].pid, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}