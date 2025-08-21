//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20

typedef struct {
    int id;
    char name[MAX_PROCESS_NAME];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;
int quantum = 2;

void add_process(int id, char* name, int burst_time) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        exit(1);
    }

    processes[num_processes].id = id;
    strcpy(processes[num_processes].name, name);
    processes[num_processes].burst_time = burst_time;
    processes[num_processes].waiting_time = 0;
    processes[num_processes].turnaround_time = 0;

    num_processes++;
}

void execute_processes() {
    int completed_processes = 0;
    int current_time = 0;
    int current_process_id = 0;

    while (completed_processes < num_processes) {
        if (current_process_id >= num_processes) {
            current_process_id = 0;
        }

        if (processes[current_process_id].burst_time > quantum) {
            processes[current_process_id].burst_time -= quantum;
            current_time += quantum;
        } else {
            processes[current_process_id].burst_time = 0;
            current_time += processes[current_process_id].burst_time;
        }

        completed_processes++;
        current_process_id++;
    }
}

void print_processes() {
    printf("Process ID\tName\tBurst Time\tWaiting Time\tTurnaround Time\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    srand(time(NULL));

    add_process(1, "Process 1", 5);
    add_process(2, "Process 2", 3);
    add_process(3, "Process 3", 8);

    execute_processes();

    print_processes();

    return 0;
}