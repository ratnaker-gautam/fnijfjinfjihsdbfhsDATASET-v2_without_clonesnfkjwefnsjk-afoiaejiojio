//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_PROCESSES 10

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int state;
} Process;

void print_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: pid=%d, arrival_time=%d, burst_time=%d, priority=%d, state=%d\n", i, processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].priority, processes[i].state);
    }
}

void simulate_cpu(Process processes[], int num_processes, int time_slice) {
    int current_time = 0;
    int finished_processes = 0;
    while (finished_processes < num_processes) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].state == 0) {
                if (current_time >= processes[i].arrival_time) {
                    processes[i].state = 1;
                    processes[i].burst_time -= time_slice;
                    current_time += time_slice;
                }
            }
        }
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].state == 1) {
                if (processes[i].burst_time <= 0) {
                    processes[i].state = 2;
                    finished_processes++;
                }
            }
        }
    }
}

int main() {
    Process processes[NUM_PROCESSES];
    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = rand() % 100;
        processes[i].burst_time = rand() % 100;
        processes[i].priority = rand() % 10;
        processes[i].state = 0;
    }
    print_processes(processes, NUM_PROCESSES);
    simulate_cpu(processes, NUM_PROCESSES, 10);
    return 0;
}