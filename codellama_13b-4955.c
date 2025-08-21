//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int start_time;
    int end_time;
    int turnaround_time;
    int waiting_time;
} process;

process processes[MAX_PROCESSES];

void initialize_processes(int n) {
    for (int i = 0; i < n; i++) {
        processes[i].pid = i;
        processes[i].arrival_time = rand() % 100;
        processes[i].burst_time = rand() % 100;
        processes[i].priority = rand() % 100;
        processes[i].start_time = -1;
        processes[i].end_time = -1;
        processes[i].turnaround_time = -1;
        processes[i].waiting_time = -1;
    }
}

int get_next_process(int time) {
    int next_process = -1;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].arrival_time <= time && processes[i].start_time == -1) {
            next_process = i;
            break;
        }
    }
    return next_process;
}

void schedule_process(int time, int next_process) {
    processes[next_process].start_time = time;
    processes[next_process].end_time = time + processes[next_process].burst_time;
}

void print_process_info(int time) {
    printf("Time: %d\n", time);
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].start_time != -1) {
            printf("Process %d: start_time = %d, end_time = %d\n", processes[i].pid, processes[i].start_time, processes[i].end_time);
        }
    }
    printf("\n");
}

void update_waiting_time(int time) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].start_time != -1 && processes[i].end_time != -1) {
            processes[i].waiting_time = processes[i].end_time - processes[i].start_time;
        }
    }
}

void update_turnaround_time(int time) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].end_time != -1) {
            processes[i].turnaround_time = processes[i].end_time - processes[i].arrival_time;
        }
    }
}

int main() {
    srand(time(NULL));
    int n = 5;
    initialize_processes(n);
    int time = 0;
    while (1) {
        int next_process = get_next_process(time);
        if (next_process == -1) {
            break;
        }
        schedule_process(time, next_process);
        print_process_info(time);
        time += 1;
    }
    update_waiting_time(time);
    update_turnaround_time(time);
    printf("Waiting time for each process:\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d: %d\n", processes[i].pid, processes[i].waiting_time);
    }
    printf("Turnaround time for each process:\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d: %d\n", processes[i].pid, processes[i].turnaround_time);
    }
    return 0;
}