//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_QUEUE_SIZE 20

typedef struct Process {
    int process_id;
    int arrival_time;
    int service_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_cpu_scheduling(Process processes[], int num_processes) {
    int i, j, current_time = 0, quantum = 0, completed = 0;
    Process* current_process = NULL;

    for (i = 0; i < num_processes; i++) {
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    while (!completed) {
        for (i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && current_process == NULL) {
                current_process = &processes[i];
            }
        }

        if (current_process) {
            current_process->waiting_time++;
            current_time++;

            if (current_process->service_time == current_process->waiting_time) {
                completed = 1;
                current_process->turnaround_time = current_time - current_process->arrival_time;
                current_process = NULL;
            }
        } else {
            current_time++;
        }

        quantum++;
    }

    for (i = 0; i < num_processes; i++) {
        printf("Process ID: %d, Arrival Time: %d, Service Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].service_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    printf("Total Quantum: %d\n", quantum);
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 4, 0, 0}
    };

    simulate_cpu_scheduling(processes, 5);

    return 0;
}