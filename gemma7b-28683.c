//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct Process {
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_PROCESSES];

void calculate_waiting_time(int i) {
    processes[i].waiting_time = processes[i].arrival_time - processes[i].execution_time;
}

void calculate_turnaround_time(int i) {
    processes[i].turnaround_time = processes[i].waiting_time + processes[i].execution_time;
}

int main() {
    int i, j, k;
    time_t t;

    // Initialize processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].execution_time = rand() % 5;
    }

    // Calculate waiting time
    for (i = 0; i < MAX_PROCESSES; i++) {
        calculate_waiting_time(i);
    }

    // Calculate turnaround time
    for (i = 0; i < MAX_PROCESSES; i++) {
        calculate_turnaround_time(i);
    }

    // Print results
    printf("Process ID\tArrival Time\tExecution Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}