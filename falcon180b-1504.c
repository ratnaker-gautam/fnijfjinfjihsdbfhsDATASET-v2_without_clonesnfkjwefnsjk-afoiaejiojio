//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20
#define INITIAL_TIME_QUANTUM 5

typedef struct {
    int process_id;
    char process_name[MAX_PROCESS_NAME];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void add_process(Process *processes, int num_processes, char name[], int burst_time) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].process_id == -1) {
            strcpy(processes[i].process_name, name);
            processes[i].process_id = i + 1;
            processes[i].burst_time = burst_time;
            break;
        }
    }
}

void execute_processes(Process *processes, int num_processes, int quantum) {
    int completed_processes = 0;
    int current_time = 0;
    int current_process_id = 1;

    while (completed_processes < num_processes) {
        if (processes[current_process_id - 1].burst_time > quantum) {
            processes[current_process_id - 1].burst_time -= quantum;
            current_time += quantum;
        } else {
            processes[current_process_id - 1].burst_time = 0;
            current_time += processes[current_process_id - 1].burst_time;
            completed_processes++;
        }

        current_process_id++;
        if (current_process_id > num_processes) {
            current_process_id = 1;
        }
    }
}

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].process_id!= -1) {
            printf("%d. %s: %d\n", processes[i].process_id, processes[i].process_name, processes[i].burst_time);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "Process 1", 10);
    add_process(processes, num_processes, "Process 2", 20);
    add_process(processes, num_processes, "Process 3", 30);

    execute_processes(processes, num_processes, INITIAL_TIME_QUANTUM);

    print_processes(processes, num_processes);

    return 0;
}