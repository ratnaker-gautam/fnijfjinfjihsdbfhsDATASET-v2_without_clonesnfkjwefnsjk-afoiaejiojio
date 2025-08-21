//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PROCESSES 4
#define TASK_TIME 5

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int current_burst_time;
    int remaining_burst_time;
    int process_index;
} Process;

Process processes[NUM_PROCESSES];

void schedule_process(int process_index) {
    Process *process = &processes[process_index];
    process->current_burst_time = 0;
    process->remaining_burst_time = process->burst_time;
}

void run_process(int process_index) {
    Process *process = &processes[process_index];
    if (process->current_burst_time < process->remaining_burst_time) {
        printf("Running process %d (%d ms remaining)\n", process->pid, process->remaining_burst_time);
        process->current_burst_time++;
        if (process->current_burst_time < process->remaining_burst_time) {
            run_process(process->process_index);
        }
    } else {
        process->current_burst_time = 0;
        process->remaining_burst_time = 0;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % TASK_TIME;
        processes[i].process_index = i;
    }

    printf("Initial process order: ");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("%d ", processes[i].pid);
    }
    printf("\n");

    while (1) {
        for (int i = 0; i < NUM_PROCESSES; i++) {
            if (processes[i].arrival_time == time(NULL)) {
                schedule_process(i);
            }
        }

        for (int i = 0; i < NUM_PROCESSES; i++) {
            run_process(i);
        }

        printf("Process order after one round: ");
        for (int i = 0; i < NUM_PROCESSES; i++) {
            printf("%d ", processes[i].pid);
        }
        printf("\n");
    }

    return 0;
}