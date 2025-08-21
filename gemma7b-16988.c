//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void initialize_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
        processes[i].burst_time = rand() % MAX_QUEUE_SIZE;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

void calculate_waiting_time(Process *processes, int current_time) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
            processes[i].waiting_time = current_time - processes[i].arrival_time;
        }
    }
}

void calculate_turnaround_time(Process *processes, int current_time) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
            processes[i].turnaround_time = current_time - processes[i].arrival_time + processes[i].burst_time;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    initialize_processes(processes, MAX_PROCESSES);

    int current_time = 0;
    while (current_time < MAX_QUEUE_SIZE * MAX_PROCESSES) {
        calculate_waiting_time(processes, current_time);
        calculate_turnaround_time(processes, current_time);

        current_time++;
    }

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}