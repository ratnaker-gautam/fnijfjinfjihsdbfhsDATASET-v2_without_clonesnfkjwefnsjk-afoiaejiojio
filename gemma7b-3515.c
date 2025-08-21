//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: inquisitive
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
    processes[i].waiting_time = 0;
    for (int j = 0; j < i; j++) {
        if (processes[j].arrival_time < processes[i].arrival_time) {
            processes[i].waiting_time++;
        }
    }
}

void calculate_turnaround_time(int i) {
    processes[i].turnaround_time = processes[i].execution_time + processes[i].waiting_time;
}

void simulate_cpu_scheduling() {
    int current_time = 0;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].arrival_time == current_time) {
            printf("Process %d arrived at time %d\n", processes[i].process_id, current_time);
            current_time += processes[i].execution_time;
            printf("Process %d completed at time %d\n", processes[i].process_id, current_time);
        }
    }
}

int main() {
    time_t t;
    srand((unsigned int) time(&t));

    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].execution_time = rand() % 5;
    }

    calculate_waiting_time(MAX_PROCESSES - 1);
    calculate_turnaround_time(MAX_PROCESSES - 1);

    simulate_cpu_scheduling();

    return 0;
}