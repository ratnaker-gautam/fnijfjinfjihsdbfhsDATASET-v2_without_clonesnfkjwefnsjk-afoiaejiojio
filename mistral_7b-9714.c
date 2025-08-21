//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 10
#define QUANTUM 10
#define COLORS 6

typedef struct {
    int pid;
    int burst_time;
    int arrival_time;
    int waiting_time;
    int turnaround_time;
    int color;
} Process;

void init_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].pid = i + 1;
        processes[i].burst_time = rand() % 50 + 1;
        processes[i].arrival_time = rand() % 20;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].color = i % COLORS;
    }
}

void rainbow_round_robin(Process processes[], int num_processes) {
    int time = 0;
    int current_process = 0;
    int completed_processes = 0;

    while (completed_processes < num_processes) {
        if (time >= processes[current_process].arrival_time) {
            if (processes[current_process].burst_time > 0) {
                if (processes[current_process].burst_time <= QUANTUM) {
                    processes[current_process].burst_time -= QUANTUM;
                    time += QUANTUM;
                    printf("\033[3%dmP%d: Executing for %d units of time\033[m\n", processes[current_process].color + 40, processes[current_process].pid, QUANTUM);
                } else {
                    processes[current_process].burst_time = 0;
                    processes[current_process].turnaround_time = time - processes[current_process].arrival_time;
                    processes[current_process].waiting_time = processes[current_process].turnaround_time - processes[current_process].burst_time;
                    completed_processes++;
                    current_process = (current_process % num_processes + 1) % num_processes;
                    printf("\033[3%dmP%d: Completed in %d units of time\033[m\n", processes[current_process].color + 40, processes[current_process].pid, processes[current_process].turnaround_time);
                }
            } else {
                current_process = (current_process % num_processes + 1) % num_processes;
            }
        } else {
            time++;
            printf("\033[3%dmP%d: Waiting at time %d\033[m\n", processes[current_process].color + 40, processes[current_process].pid, time);
        }
    }
}

int main() {
    srand(time(NULL));
    Process processes[MAX_PROCESSES];
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    init_processes(processes, num_processes);
    rainbow_round_robin(processes, num_processes);

    return 0;
}