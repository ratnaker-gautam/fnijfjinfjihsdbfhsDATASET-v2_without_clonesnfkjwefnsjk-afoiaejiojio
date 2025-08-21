//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>

#define MAX_PROCESSORS 8

typedef struct Process {
    int id;
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
} Process;

void schedule(Process *processes, int num_processes) {
    // Round robin algorithm with preemption
    int current_processor = 0;
    int time_quantum = 10;

    for (int i = 0; i < num_processes; i++) {
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    while (!processes[num_processes - 1].turnaround_time) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].cpu_burst > 0 && processes[i].waiting_time == 0) {
                processes[i].waiting_time = time_quantum;
                current_processor = i;
            }
        }

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].waiting_time > 0) {
                processes[i].waiting_time--;
            }
        }

        processes[current_processor].cpu_burst--;

        if (processes[current_processor].cpu_burst == 0) {
            processes[current_processor].turnaround_time = time_quantum + processes[current_processor].waiting_time;
        }
    }
}

int main() {
    Process processes[] = {
        {1, 5, 0, 0},
        {2, 4, 0, 0},
        {3, 2, 0, 0},
        {4, 3, 0, 0}
    };

    schedule(processes, 4);

    for (int i = 0; i < 4; i++) {
        printf("Process %d: Waiting Time = %d, Turnaround Time = %d\n", processes[i].id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}