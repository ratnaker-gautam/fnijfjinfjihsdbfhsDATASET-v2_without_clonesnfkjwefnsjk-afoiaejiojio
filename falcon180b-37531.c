//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20

typedef struct {
    char name[MAX_PROCESS_NAME];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void add_process(Process *processes, int num_processes, char *name, int priority, int burst_time) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        exit(1);
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME);
    processes[num_processes].priority = priority;
    processes[num_processes].burst_time = burst_time;
    processes[num_processes].waiting_time = 0;
    processes[num_processes].turnaround_time = 0;

    num_processes++;
}

void execute_processes(Process *processes, int num_processes) {
    int current_time = 0;
    int completed_processes = 0;
    int current_process = 0;

    while (completed_processes < num_processes) {
        if (current_time >= processes[current_process].burst_time) {
            processes[current_process].turnaround_time = current_time - processes[current_process].burst_time + processes[current_process].waiting_time;
            completed_processes++;
        } else {
            current_time += 1;
        }

        if (current_time == processes[current_process].burst_time) {
            current_process = (current_process + 1) % num_processes;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "Process 1", 3, 5);
    add_process(processes, num_processes, "Process 2", 2, 3);
    add_process(processes, num_processes, "Process 3", 1, 8);

    execute_processes(processes, num_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: Name - %s, Priority - %d, Burst Time - %d, Waiting Time - %d, Turnaround Time - %d\n", i + 1, processes[i].name, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}