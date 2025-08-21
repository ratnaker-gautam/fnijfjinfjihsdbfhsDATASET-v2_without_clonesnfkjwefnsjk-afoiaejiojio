//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct Process {
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} Process;

void round_robin(Process processes[], int n) {
    int current_time = 0;
    int i = 0;

    for (int k = 0; k < n; k++) {
        processes[k].waiting_time = current_time - processes[k].arrival_time;
    }

    while (current_time < processes[0].execution_time) {
        processes[i].execution_time--;
        current_time++;

        if (processes[i].execution_time == 0) {
            processes[i].waiting_time = current_time - processes[i].arrival_time;
            processes[i].turnaround_time = current_time - processes[i].arrival_time;
            i = (i + 1) % n;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    // Create and initialize processes
    processes[0].process_id = 1;
    processes[0].arrival_time = 0;
    processes[0].execution_time = 5;

    processes[1].process_id = 2;
    processes[1].arrival_time = 2;
    processes[1].execution_time = 4;

    processes[2].process_id = 3;
    processes[2].arrival_time = 4;
    processes[2].execution_time = 3;

    processes[3].process_id = 4;
    processes[3].arrival_time = 6;
    processes[3].execution_time = 2;

    processes[4].process_id = 5;
    processes[4].arrival_time = 8;
    processes[4].execution_time = 4;

    round_robin(processes, MAX_PROCESSES);

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}