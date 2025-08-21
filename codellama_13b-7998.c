//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: peaceful
// CPU Scheduling Algorithm Example Program in C
#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
};

void print_processes(struct Process processes[], int num_processes) {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("P%d: Arrival time = %d, Burst time = %d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time);
    }
}

void schedule_processes(struct Process processes[], int num_processes) {
    int current_time = 0;
    int completed_processes = 0;
    while (completed_processes < num_processes) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time) {
                if (processes[i].burst_time > 0) {
                    processes[i].burst_time--;
                    current_time++;
                } else {
                    completed_processes++;
                }
            }
        }
    }
    for (int i = 0; i < num_processes; i++) {
        processes[i].turnaround_time = current_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    }
}

int main() {
    struct Process processes[] = {
        {1, 0, 10, 0, 0},
        {2, 2, 5, 0, 0},
        {3, 4, 8, 0, 0}
    };
    int num_processes = sizeof(processes) / sizeof(struct Process);
    print_processes(processes, num_processes);
    schedule_processes(processes, num_processes);
    for (int i = 0; i < num_processes; i++) {
        printf("P%d: Turnaround time = %d, Waiting time = %d\n", processes[i].pid, processes[i].turnaround_time, processes[i].waiting_time);
    }
    return 0;
}