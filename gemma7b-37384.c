//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surprised
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_SCHEDULE_SIZE 10

typedef struct Process {
    int process_id;
    char name[20];
    int arrival_time;
    int execution_time;
    int remaining_time;
} Process;

Process processes[MAX_PROCESSES];

void schedule_process(Process *process) {
    process->remaining_time--;
    if (process->remaining_time == 0) {
        printf("Process %d (%s) completed.\n", process->process_id, process->name);
    } else {
        printf("Process %d (%s) is running.\n", process->process_id, process->name);
    }
}

void simulate_cpu_scheduling() {
    int current_time = 0;
    for (int i = 0; i < MAX_SCHEDULE_SIZE; i++) {
        for (int j = 0; j < MAX_PROCESSES; j++) {
            if (processes[j].arrival_time <= current_time && processes[j].remaining_time > 0) {
                schedule_process(&processes[j]);
            }
        }
        current_time++;
    }
}

int main() {
    // Initialize processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_SCHEDULE_SIZE;
        processes[i].execution_time = rand() % 5;
        processes[i].remaining_time = processes[i].execution_time;
    }

    // Simulate CPU scheduling
    simulate_cpu_scheduling();

    return 0;
}