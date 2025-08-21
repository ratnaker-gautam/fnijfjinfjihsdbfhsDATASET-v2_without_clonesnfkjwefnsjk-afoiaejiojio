//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

struct Process {
    int process_id;
    int arrival_time;
    int service_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_waiting_time(struct Process *process) {
    process->waiting_time = process->arrival_time - process->service_time;
}

void calculate_turn_around_time(struct Process *process) {
    process->turn_around_time = process->waiting_time + process->service_time;
}

void simulate_cpu_scheduling(struct Process *processes) {
    int time = 0;
    int processes_completed = 0;

    while (processes_completed < MAX_PROCESSES) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time <= time && processes[i].service_time > 0) {
                processes[i].service_time--;
                if (processes[i].service_time == 0) {
                    calculate_waiting_time(&processes[i]);
                    calculate_turn_around_time(&processes[i]);
                    processes_completed++;
                }
            }
        }

        time++;
    }
}

int main() {
    struct Process processes[MAX_PROCESSES];

    // Initialize processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i;
        processes[i].arrival_time = rand() % 10;
        processes[i].service_time = rand() % 5;
    }

    // Simulate CPU scheduling
    simulate_cpu_scheduling(processes);

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}