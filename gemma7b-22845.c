//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_cpu_scheduling(Process processes[]) {
    int current_time = 0;
    int completed_processes = 0;
    int quantum = 5;

    while (!completed_processes) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
                processes[i].waiting_time++;
                processes[i].burst_time--;
                current_time++;

                if (processes[i].burst_time == 0) {
                    completed_processes++;
                    processes[i].turnaround_time = current_time - processes[i].arrival_time;
                }
            }
        }

        current_time++;
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    // Create and initialize processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    // Simulate CPU scheduling
    simulate_cpu_scheduling(processes);

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}