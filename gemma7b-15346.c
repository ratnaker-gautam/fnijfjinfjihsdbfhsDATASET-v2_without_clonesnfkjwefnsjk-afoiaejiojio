//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void create_process(Process *process, int i) {
    process[i].process_id = i + 1;
    process[i].arrival_time = rand() % MAX_QUEUE_SIZE;
    process[i].burst_time = rand() % MAX_QUEUE_SIZE;
    process[i].waiting_time = 0;
    process[i].turnaround_time = 0;
}

void calculate_waiting_time(Process *process, int i) {
    process[i].waiting_time = process[i].arrival_time - process[i].burst_time;
}

void calculate_turnaround_time(Process *process, int i) {
    process[i].turnaround_time = process[i].waiting_time + process[i].burst_time;
}

int main() {
    srand(time(NULL));

    Process processes[MAX_PROCESS];
    for (int i = 0; i < MAX_PROCESS; i++) {
        create_process(processes, i);
    }

    for (int i = 0; i < MAX_PROCESS; i++) {
        calculate_waiting_time(processes, i);
    }

    for (int i = 0; i < MAX_PROCESS; i++) {
        calculate_turnaround_time(processes, i);
    }

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}