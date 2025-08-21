//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int process_id;
    char process_name[MAX_PROCESS_NAME_LENGTH];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;
int quantum = 2;

void add_process(char* name, int burst_time) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].process_id = num_processes + 1;
    strncpy(processes[num_processes].process_name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].burst_time = burst_time;
    processes[num_processes].waiting_time = 0;
    processes[num_processes].turnaround_time = 0;

    num_processes++;
}

int compare_processes(const void* a, const void* b) {
    Process* process_a = (Process*)a;
    Process* process_b = (Process*)b;

    if (process_a->burst_time < process_b->burst_time) {
        return -1;
    } else if (process_a->burst_time > process_b->burst_time) {
        return 1;
    } else {
        return 0;
    }
}

void execute_processes() {
    qsort(processes, num_processes, sizeof(Process), compare_processes);

    int current_time = 0;
    int completed_processes = 0;

    while (completed_processes < num_processes) {
        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].burst_time > current_time) {
                break;
            }
        }

        if (i == num_processes) {
            completed_processes = num_processes;
        } else {
            current_time += quantum;
            processes[i].waiting_time += current_time - processes[i].burst_time;
            processes[i].turnaround_time = current_time - processes[i].burst_time + processes[i].waiting_time;
            current_time = processes[i].turnaround_time;
        }
    }
}

void print_processes() {
    printf("Process ID   Process Name   Burst Time   Waiting Time   Turnaround Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-6d%-20s%-10d%-16d%-16d\n", processes[i].process_id, processes[i].process_name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    add_process("Process 1", 5);
    add_process("Process 2", 3);
    add_process("Process 3", 8);

    execute_processes();

    print_processes();

    return 0;
}