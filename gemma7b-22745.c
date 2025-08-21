//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_QUEUE_SIZE 10

typedef struct process {
    int process_id;
    char name[20];
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;

void round_robin(process *processes, int num_processes) {
    int current_time = 0;
    int quantum = 5;
    int i = 0;

    processes[0].waiting_time = 0;

    while (current_time < processes[num_processes - 1].turnaround_time) {
        for (i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
                processes[i].burst_time--;
                processes[i].waiting_time++;
                current_time++;
            }
        }

        current_time++;
    }
}

int main() {
    process processes[MAX_PROCESS];

    // Create processes
    processes[0].process_id = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].arrival_time = 0;
    processes[0].burst_time = 8;

    processes[1].process_id = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;

    processes[2].process_id = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].arrival_time = 4;
    processes[2].burst_time = 6;

    processes[3].process_id = 4;
    strcpy(processes[3].name, "Process D");
    processes[3].arrival_time = 6;
    processes[3].burst_time = 2;

    processes[4].process_id = 5;
    strcpy(processes[4].name, "Process E");
    processes[4].arrival_time = 8;
    processes[4].burst_time = 3;

    round_robin(processes, 5);

    // Print results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}