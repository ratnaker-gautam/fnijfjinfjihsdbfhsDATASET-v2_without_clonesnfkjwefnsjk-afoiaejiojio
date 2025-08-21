//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct Process {
    int process_id;
    char name[20];
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void schedule_processes(Process processes[]) {
    int i, j, current_time = 0, quantum = 5;
    processes[0].waiting_time = 0;

    for (i = 0; i < MAX_PROCESSES; i++) {
        for (j = 0; j < MAX_PROCESSES; j++) {
            if (processes[j].arrival_time <= current_time && processes[j].burst_time > 0) {
                processes[j].waiting_time++;
            }
        }

        current_time++;

        if (processes[i].burst_time > 0) {
            processes[i].burst_time--;
            processes[i].waiting_time--;
            processes[i].turnaround_time = current_time - processes[i].arrival_time;
        } else if (processes[i].waiting_time > 0) {
            processes[i].waiting_time--;
        }

        if (quantum-- == 0) {
            current_time++;
            quantum = 5;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    // Create and initialize processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
    }

    schedule_processes(processes);

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}