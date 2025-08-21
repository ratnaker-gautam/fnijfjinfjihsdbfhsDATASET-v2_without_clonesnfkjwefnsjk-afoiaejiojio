//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int status;
};

void simulate_cpu_scheduling(struct process processes[]) {
    int i, j, current_time = 0, completed_processes = 0;
    struct process *current_process = NULL;

    // Calculate the total time for all processes
    int total_time = 0;
    for (i = 0; i < MAX_PROCESSES; i++) {
        total_time += processes[i].burst_time;
    }

    // Simulate the time evolution
    while (completed_processes < MAX_PROCESSES) {
        // Check if a process has arrived
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time == current_time) {
                current_process = &processes[i];
                current_process->status = 1;
            }
        }

        // If a process is ready, execute it
        if (current_process) {
            current_process->waiting_time++;
            current_time++;
            current_process->burst_time--;

            // Check if the process is completed
            if (current_process->burst_time == 0) {
                completed_processes++;
                current_process->status = 2;
            }
        }

        // Increment the current time
        current_time++;
    }

    // Calculate the turnaround time for each process
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }

    // Print the results
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    struct process processes[MAX_PROCESSES] = {
        {1, 0, 5, 0, 0, 0},
        {2, 2, 4, 0, 0, 0},
        {3, 3, 3, 0, 0, 0},
        {4, 4, 2, 0, 0, 0},
        {5, 5, 6, 0, 0, 0}
    };

    simulate_cpu_scheduling(processes);

    return 0;
}