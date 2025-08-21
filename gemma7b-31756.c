//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct Process {
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_cpu_scheduling(Process processes[]) {
    int time_quantum = 5;
    int current_time = 0;
    int completed_processes = 0;

    while (!completed_processes) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time > 0) {
                processes[i].waiting_time++;
            }

            if (processes[i].waiting_time == time_quantum) {
                processes[i].burst_time--;
                processes[i].waiting_time = 0;

                if (processes[i].burst_time == 0) {
                    completed_processes++;
                }
            }
        }

        current_time++;
    }

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Name: %s, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    // Create processes
    processes[0].process_id = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].burst_time = 8;

    processes[1].process_id = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].burst_time = 10;

    processes[2].process_id = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].burst_time = 6;

    processes[3].process_id = 4;
    strcpy(processes[3].name, "Process D");
    processes[3].burst_time = 4;

    processes[4].process_id = 5;
    strcpy(processes[4].name, "Process E");
    processes[4].burst_time = 2;

    // Simulate CPU scheduling
    simulate_cpu_scheduling(processes);

    return 0;
}