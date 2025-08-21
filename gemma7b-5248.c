//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_QUEUE_SIZE 5

struct Process {
    int process_id;
    char status;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void simulate_cpu_scheduling(struct Process processes[]) {
    int i, j;
    int quantum = 0;
    int ready_queue[MAX_QUEUE_SIZE] = {0};
    int completed_processes = 0;

    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].status = 'S';
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    while (!completed_processes) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].status == 'R' && processes[i].burst_time > 0) {
                processes[i].burst_time--;
                quantum++;

                if (processes[i].burst_time == 0) {
                    processes[i].status = 'C';
                    completed_processes++;
                }
            }
        }

        if (quantum % 2 == 0) {
            for (j = 0; j < MAX_QUEUE_SIZE; j++) {
                if (ready_queue[j] != 0) {
                    processes[ready_queue[j]].waiting_time++;
                }
            }
        }

        quantum = 0;
    }

    for (i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main() {
    struct Process processes[MAX_PROCESS] = {
        {1, 'S', 5, 0, 0},
        {2, 'S', 3, 0, 0},
        {3, 'S', 8, 0, 0},
        {4, 'S', 2, 0, 0},
        {5, 'S', 4, 0, 0},
        {6, 'S', 6, 0, 0},
        {7, 'S', 1, 0, 0},
        {8, 'S', 9, 0, 0},
        {9, 'S', 3, 0, 0},
        {10, 'S', 7, 0, 0}
    };

    simulate_cpu_scheduling(processes);

    return 0;
}