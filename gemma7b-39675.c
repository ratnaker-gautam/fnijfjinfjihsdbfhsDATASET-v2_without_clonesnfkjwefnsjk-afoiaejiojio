//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

typedef struct Process {
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void roundRobin(Process processes[], int quantum) {
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESS && processes[i].waiting_time <= current_time; i++) {
            processes[i].waiting_time -= quantum;
            processes[i].turnaround_time = current_time + processes[i].burst_time;
            completed = 1;
        }

        current_time++;
    }
}

int main() {
    Process processes[MAX_PROCESS];

    // Create processes
    processes[0].process_id = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].burst_time = 5;
    processes[0].waiting_time = 0;

    processes[1].process_id = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].burst_time = 8;
    processes[1].waiting_time = 0;

    processes[2].process_id = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].burst_time = 3;
    processes[2].waiting_time = 0;

    // Round Robin scheduling
    roundRobin(processes, 2);

    // Print results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Name: %s, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}