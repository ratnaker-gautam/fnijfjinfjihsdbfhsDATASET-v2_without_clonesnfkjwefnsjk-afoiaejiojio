//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct Process {
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_cpu_scheduling(Process processes[]) {
    int current_time = 0;
    int quantum = 5;
    int completed_processes = 0;

    while (!completed_processes) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time > 0) {
                processes[i].waiting_time++;
                processes[i].burst_time--;
                current_time++;

                if (processes[i].burst_time == 0) {
                    completed_processes++;
                    processes[i].turnaround_time = current_time - processes[i].waiting_time;
                }
            }
        }

        if (completed_processes < MAX_PROCESSES) {
            sleep(quantum);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {1, "A", 8, 0, 0},
        {2, "B", 10, 0, 0},
        {3, "C", 6, 0, 0},
        {4, "D", 7, 0, 0},
        {5, "E", 9, 0, 0}
    };

    simulate_cpu_scheduling(processes);

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Name: %s, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}