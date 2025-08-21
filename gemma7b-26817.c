//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_waiting_time(struct process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].waiting_time = processes[i].arrival_time - processes[i].burst_time;
    }
}

void calculate_turn_around_time(struct process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int i;

    // Initialize processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
    }

    // Calculate waiting time
    calculate_waiting_time(processes);

    // Calculate turn-around time
    calculate_turn_around_time(processes);

    // Print results
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turn-around Time: %d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}