//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_process_statistics(Process *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].waiting_time = processes[i].arrival_time - processes[i].burst_time;
        processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

void round_robin(Process *processes) {
    int current_time = 0;
    int processes_completed = 0;

    while (processes_completed < MAX_PROCESSES) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
                processes[i].burst_time--;
                current_time++;

                if (processes[i].burst_time == 0) {
                    processes_completed++;
                }
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    // Create processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
    }

    // Calculate process statistics
    calculate_process_statistics(processes);

    // Round robin scheduling
    round_robin(processes);

    // Print process statistics
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}