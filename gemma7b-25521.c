//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: excited
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_PROCESSORS 2
#define MAX_SCHEDULE_SIZE 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void calculate_waiting_time(Process *process) {
    int total_waiting_time = 0;
    for (int i = 0; i < process->arrival_time; i++) {
        total_waiting_time++;
    }
    process->waiting_time = total_waiting_time;
}

void calculate_turnaround_time(Process *process) {
    process->turnaround_time = process->waiting_time + process->burst_time;
}

void schedule_processes(Process *processes, int num_processes) {
    int i = 0;
    for (int quantum = 0; quantum < MAX_SCHEDULE_SIZE; quantum++) {
        for (i = 0; i < num_processes && processes[i].arrival_time <= quantum; i++) {
            printf("Process %d is running...\n", processes[i].process_id);
            processes[i].waiting_time--;
            processes[i].burst_time--;
            if (processes[i].waiting_time == 0) {
                calculate_turnaround_time(&processes[i]);
                printf("Process %d completed...\n", processes[i].process_id);
            }
        }
    }
}

int main() {
    Process processes[5] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 1, 0, 0}
    };

    schedule_processes(processes, 5);

    return 0;
}