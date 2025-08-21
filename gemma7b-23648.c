//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void roundRobin(Process *processes, int quantum) {
    int i = 0;
    int current_time = 0;
    processes[i].waiting_time = 0;

    while (processes[i].waiting_time < MAX_PROCESS) {
        if (processes[i].arrival_time <= current_time) {
            processes[i].waiting_time++;
            current_time++;

            if (processes[i].burst_time > 0) {
                processes[i].burst_time--;
            } else {
                processes[i].turn_around_time = current_time - processes[i].arrival_time;
                processes[i].waiting_time = 0;
                i++;
            }
        } else {
            current_time++;
        }
    }
}

int main() {
    Process processes[MAX_PROCESS] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 3, 3, 0, 0},
        {4, 4, 2, 0, 0},
        {5, 5, 1, 0, 0}
    };

    roundRobin(processes, 2);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}