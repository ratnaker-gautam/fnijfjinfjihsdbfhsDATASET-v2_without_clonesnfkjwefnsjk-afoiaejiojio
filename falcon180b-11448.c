//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LEN 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;

process processes[MAX_PROCESSES];
int num_processes = 0;
int current_time = 0;
int quantum = 2;

void add_process(char* name, int burst_time) {
    if (num_processes >= MAX_PROCESSES) {
        printf("ERROR: Too many processes.\n");
        return;
    }

    processes[num_processes].pid = num_processes + 1;
    strcpy(processes[num_processes].name, name);
    processes[num_processes].burst_time = burst_time;
    processes[num_processes].waiting_time = 0;
    processes[num_processes].turnaround_time = 0;

    num_processes++;
}

void execute_processes() {
    while (num_processes > 0) {
        if (current_time >= processes[0].burst_time) {
            processes[0].turnaround_time = current_time - processes[0].burst_time - processes[0].waiting_time;
            printf("Process %d completed. Turnaround time: %d\n", processes[0].pid, processes[0].turnaround_time);
            num_processes--;
            for (int i = 0; i < num_processes; i++) {
                processes[i] = processes[i + 1];
            }
        } else {
            printf("Executing process %d\n", processes[0].pid);
            current_time += quantum;
            processes[0].burst_time -= quantum;
        }
    }
}

void main() {
    srand(time(NULL));

    add_process("Process 1", rand() % 10 + 1);
    add_process("Process 2", rand() % 10 + 1);
    add_process("Process 3", rand() % 10 + 1);

    execute_processes();
}