//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define NUM_PROCESSES 10

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
} Process;

void print_process(Process *process) {
    printf("Process %d: arrival time = %d, burst time = %d, priority = %d, remaining time = %d\n",
           process->pid, process->arrival_time, process->burst_time, process->priority, process->remaining_time);
}

int main() {
    Process processes[NUM_PROCESSES] = {
        {1, 0, 3, 1},
        {2, 1, 5, 2},
        {3, 2, 8, 3},
        {4, 3, 4, 4},
        {5, 4, 7, 5},
        {6, 5, 2, 6},
        {7, 6, 9, 7},
        {8, 7, 10, 8},
        {9, 8, 6, 9},
        {10, 9, 4, 10}
    };

    int time = 0;
    int i;
    for (i = 0; i < NUM_PROCESSES; i++) {
        print_process(&processes[i]);
    }

    while (time < 100) {
        for (i = 0; i < NUM_PROCESSES; i++) {
            if (processes[i].remaining_time > 0) {
                processes[i].remaining_time--;
                if (processes[i].remaining_time == 0) {
                    printf("Process %d finished at time %d\n", processes[i].pid, time);
                }
            }
        }
        time++;
    }

    return 0;
}