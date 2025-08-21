//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct process {
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turn_around_time;
} process;

process processes[MAX_PROCESSES];

void simulate_cpu(int quantum) {
    int i = 0;
    int current_time = 0;
    int completed_processes = 0;

    while (completed_processes < MAX_PROCESSES) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].execution_time > 0) {
                processes[i].execution_time--;
                processes[i].waiting_time++;

                if (processes[i].execution_time == 0) {
                    completed_processes++;
                    processes[i].turn_around_time = current_time - processes[i].arrival_time;
                }
            }
        }

        current_time++;
    }
}

int main() {
    int i;
    int quantum = 5;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
        processes[i].execution_time = rand() % MAX_QUEUE_SIZE;
    }

    simulate_cpu(quantum);

    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Arrival Time: %d, Execution Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}