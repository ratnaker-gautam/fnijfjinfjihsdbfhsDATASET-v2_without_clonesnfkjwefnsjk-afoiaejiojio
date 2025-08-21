//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process {
    int process_id;
    char name[20];
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_waiting_time(Process *process) {
    process->waiting_time = process->arrival_time - process->execution_time;
}

void calculate_turn_around_time(Process *process) {
    process->turn_around_time = process->waiting_time + process->execution_time;
}

void simulate_cpu(Process *processes) {
    int current_time = 0;
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].waiting_time = -1;
        processes[i].turn_around_time = -1;
    }

    while (current_time < processes[0].arrival_time) {
        current_time++;
    }

    for (int i = 0; i < MAX_PROCESS; i++) {
        if (processes[i].arrival_time == current_time) {
            processes[i].waiting_time = current_time - processes[i].arrival_time;
            current_time += processes[i].execution_time;
        }
    }

    for (int i = 0; i < MAX_PROCESS; i++) {
        calculate_turn_around_time(&processes[i]);
    }
}

int main() {
    Process processes[MAX_PROCESS];

    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].arrival_time = rand() % 10;
        processes[i].execution_time = rand() % 5;
    }

    simulate_cpu(processes);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}