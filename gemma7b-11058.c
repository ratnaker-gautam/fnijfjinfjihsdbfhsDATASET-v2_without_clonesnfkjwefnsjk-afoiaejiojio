//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void schedule(struct process processes[]) {
    int i = 0;
    int quantum = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time > quantum) {
                processes[i].waiting_time++;
            } else {
                processes[i].burst_time--;
                quantum = processes[i].burst_time;
            }
        }

        completed = 1;
        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].burst_time == 0) {
                completed = 0;
                processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
            }
        }
    }
}

int main() {
    struct process processes[MAX_PROCESSES];

    // Create processes
    processes[0] = (struct process){1, 5, 0, 0};
    processes[1] = (struct process){2, 3, 0, 0};
    processes[2] = (struct process){3, 4, 0, 0};
    processes[3] = (struct process){4, 2, 0, 0};
    processes[4] = (struct process){5, 6, 0, 0};

    // Schedule processes
    schedule(processes);

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}