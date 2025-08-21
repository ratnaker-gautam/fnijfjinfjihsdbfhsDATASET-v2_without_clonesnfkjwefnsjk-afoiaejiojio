//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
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
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
        processes[i].burst_time = rand() % MAX_QUEUE_SIZE;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].status = 0;
    }
}

void simulate_round_robin(Process *processes) {
    int current_time = 0;
    int quantum = 5;
    int i = 0;

    while (!processes[i].status && current_time < MAX_QUEUE_SIZE) {
        if (processes[i].remaining_time > 0) {
            processes[i].remaining_time--;
            current_time++;
        } else {
            processes[i].status = 1;
            i = (i + 1) % MAX_PROCESSES;
            current_time++;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    initialize_processes(processes);
    simulate_round_robin(processes);

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d completed at time %d\n", processes[i].process_id, processes[i].arrival_time + processes[i].burst_time);
    }

    return 0;
}