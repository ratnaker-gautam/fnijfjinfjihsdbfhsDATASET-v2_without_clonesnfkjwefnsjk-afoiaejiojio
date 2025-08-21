//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    char name[20];
    int arrival_time;
    int burst_time;
    int remaining_time;
    int status;
} Process;

void initialize_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].process_id = i + 1;
        processes[i].status = 0;
    }
}

void simulate_arrival(Process *processes) {
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
    }
}

void calculate_remaining_time(Process *processes) {
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].remaining_time = processes[i].burst_time;
    }
}

void execute_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESS; i++) {
        if (processes[i].status == 1) {
            processes[i].remaining_time--;
            if (processes[i].remaining_time == 0) {
                processes[i].status = 2;
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESS];
    initialize_processes(processes);
    simulate_arrival(processes);
    calculate_remaining_time(processes);
    execute_processes(processes);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Status: %d, Remaining Time: %d\n", processes[i].process_id, processes[i].status, processes[i].remaining_time);
    }

    return 0;
}