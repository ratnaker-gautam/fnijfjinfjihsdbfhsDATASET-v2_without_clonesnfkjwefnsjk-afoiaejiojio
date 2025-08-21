//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PROCESSES 5
#define MAX_PRIORITY 10
#define MIN_PRIORITY 1
#define TIME_QUANTUM 2 // in seconds

struct process {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void print_processes(struct process processes[], int num_processes) {
    printf("Process ID\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", processes[i].id, processes[i].priority, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

void execute_processes(struct process processes[], int num_processes, int quantum) {
    int completed_processes = 0;
    int current_time = 0;
    while (completed_processes < num_processes) {
        int smallest_burst_time = MAX_PRIORITY;
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].burst_time > 0 && processes[i].burst_time <= smallest_burst_time) {
                smallest_burst_time = processes[i].burst_time;
            }
        }
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].burst_time == smallest_burst_time && processes[i].burst_time > 0) {
                if (current_time >= processes[i].waiting_time) {
                    processes[i].burst_time -= quantum;
                    if (processes[i].burst_time == 0) {
                        processes[i].turnaround_time = current_time - processes[i].waiting_time + processes[i].burst_time;
                        completed_processes++;
                    } else {
                        processes[i].waiting_time = 0;
                    }
                } else {
                    processes[i].waiting_time -= quantum;
                }
            }
        }
        current_time += quantum;
    }
}

int main() {
    struct process processes[NUM_PROCESSES] = {{1, 5, 3}, {2, 3, 1}, {3, 2, 2}, {4, 6, 4}, {5, 4, 2}};
    print_processes(processes, NUM_PROCESSES);
    execute_processes(processes, NUM_PROCESSES, TIME_QUANTUM);
    print_processes(processes, NUM_PROCESSES);
    return 0;
}