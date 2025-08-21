//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_cpu_scheduling(Process processes[]) {
    int current_time = 0;
    int completed_processes = 0;
    int quantum = 2;

    while (!completed_processes) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
                processes[i].waiting_time++;
                processes[i].burst_time--;
                if (processes[i].burst_time == 0) {
                    completed_processes++;
                    processes[i].turnaround_time = current_time - processes[i].arrival_time;
                }
            }
        }

        current_time++;
        if (current_time % quantum == 0) {
            printf("Time: %d\n", current_time);
            for (int i = 0; i < MAX_PROCESSES; i++) {
                printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
            }
            printf("\n");
        }
    }

    printf("All processes completed.\n");
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 1, 0, 0}
    };

    simulate_cpu_scheduling(processes);

    return 0;
}