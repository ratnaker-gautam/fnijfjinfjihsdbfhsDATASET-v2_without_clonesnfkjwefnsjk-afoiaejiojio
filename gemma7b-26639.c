//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: introspective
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
    // Calculate the total waiting time for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].waiting_time = 0;
        for (int j = 0; j < MAX_PROCESSES; j++) {
            if (processes[j].process_id != processes[i].process_id) {
                processes[i].waiting_time += processes[j].burst_time;
            }
        }
    }

    // Calculate the turnaround time for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].turnaround_time = processes[i].burst_time + processes[i].waiting_time;
    }

    // Print the results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Name: %s, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    // Create and initialize the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 10;
    }

    // Simulate the CPU scheduling algorithm
    simulate_cpu_scheduling(processes);

    return 0;
}