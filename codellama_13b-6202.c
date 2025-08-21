//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Romeo and Juliet
#include <stdio.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int turnaround_time;
    int waiting_time;
    int completed;
};

void print_process(struct Process *process) {
    printf("Process %d: ", process->pid);
    printf("Arrival time = %d, ", process->arrival_time);
    printf("Burst time = %d, ", process->burst_time);
    printf("Priority = %d, ", process->priority);
    printf("Turnaround time = %d, ", process->turnaround_time);
    printf("Waiting time = %d\n", process->waiting_time);
}

void rr_scheduling(struct Process *processes, int n, int time_slice) {
    int i, j, k;
    int time = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
    int completed = 0;

    for (i = 0; i < n; i++) {
        processes[i].completed = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
    }

    while (completed < n) {
        for (i = 0; i < n; i++) {
            if (processes[i].arrival_time <= time && processes[i].completed == 0) {
                if (processes[i].burst_time > time_slice) {
                    processes[i].burst_time -= time_slice;
                    time += time_slice;
                } else {
                    time += processes[i].burst_time;
                    processes[i].completed = 1;
                    completed++;
                }

                processes[i].turnaround_time = time - processes[i].arrival_time;
                processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
            }
        }
    }

    for (i = 0; i < n; i++) {
        total_turnaround_time += processes[i].turnaround_time;
        total_waiting_time += processes[i].waiting_time;
    }

    printf("Round Robin Scheduling Results:\n");
    printf("Average Turnaround Time = %.2f\n", (float)total_turnaround_time / n);
    printf("Average Waiting Time = %.2f\n", (float)total_waiting_time / n);

    for (i = 0; i < n; i++) {
        print_process(&processes[i]);
    }
}

int main() {
    struct Process processes[] = {
        {1, 0, 10, 5, 0, 0, 0},
        {2, 2, 5, 3, 0, 0, 0},
        {3, 3, 8, 1, 0, 0, 0},
        {4, 5, 6, 4, 0, 0, 0},
        {5, 6, 7, 2, 0, 0, 0}
    };

    int n = sizeof(processes) / sizeof(processes[0]);
    int time_slice = 2;

    rr_scheduling(processes, n, time_slice);

    return 0;
}