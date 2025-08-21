//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of processes
#define MAX_PROCESSES 10

// Define the maximum time quantum
#define MAX_TIME_QUANTUM 100

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void execute_processes(struct process *processes, int num_processes) {
    int current_time = 0;
    int completed_processes = 0;
    int current_process_id = 0;

    // Execute each process
    for (int i = 0; i < num_processes; i++) {
        while (processes[current_process_id].burst_time > 0 && current_time >= processes[current_process_id].waiting_time) {
            if (current_time + processes[current_process_id].burst_time > MAX_TIME_QUANTUM) {
                processes[current_process_id].burst_time -= MAX_TIME_QUANTUM;
                current_time += MAX_TIME_QUANTUM;
            } else {
                processes[current_process_id].burst_time -= current_time + processes[current_process_id].waiting_time;
                current_time += processes[current_process_id].burst_time;
            }
        }

        if (processes[current_process_id].burst_time == 0) {
            completed_processes++;
        }

        current_process_id = (current_process_id + 1) % num_processes;
    }

    printf("Completed %d out of %d processes.\n", completed_processes, num_processes);
}

int main() {
    struct process processes[MAX_PROCESSES];

    // Initialize the processes
    processes[0].id = 0;
    processes[0].burst_time = 5;
    processes[0].waiting_time = 0;
    processes[0].turnaround_time = 0;

    processes[1].id = 1;
    processes[1].burst_time = 3;
    processes[1].waiting_time = 0;
    processes[1].turnaround_time = 0;

    processes[2].id = 2;
    processes[2].burst_time = 8;
    processes[2].waiting_time = 0;
    processes[2].turnaround_time = 0;

    // Execute the processes
    execute_processes(processes, 3);

    return 0;
}