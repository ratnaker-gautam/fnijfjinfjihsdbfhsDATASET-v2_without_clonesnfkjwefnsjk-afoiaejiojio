//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PROCESSES 10

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int turnaround_time;
    int waiting_time;
    bool completed;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int arrival_time, int burst_time, int priority) {
    processes[num_processes].pid = num_processes + 1;
    processes[num_processes].arrival_time = arrival_time;
    processes[num_processes].burst_time = burst_time;
    processes[num_processes].priority = priority;
    processes[num_processes].turnaround_time = -1;
    processes[num_processes].waiting_time = -1;
    processes[num_processes].completed = false;
    num_processes++;
}

void sort_processes(void) {
    for (int i = 0; i < num_processes; i++) {
        for (int j = 0; j < num_processes - 1; j++) {
            if (processes[j].arrival_time > processes[j + 1].arrival_time) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void run_scheduler(void) {
    int current_time = 0;
    while (num_processes > 0) {
        int process_index = -1;
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time) {
                process_index = i;
                break;
            }
        }
        if (process_index != -1) {
            int burst_time = processes[process_index].burst_time;
            int priority = processes[process_index].priority;
            if (burst_time > 0) {
                processes[process_index].burst_time--;
                current_time++;
            } else {
                processes[process_index].completed = true;
                num_processes--;
            }
        }
    }
}

void print_results(void) {
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: Turnaround Time = %d, Waiting Time = %d\n", processes[i].pid, processes[i].turnaround_time, processes[i].waiting_time);
    }
}

int main(void) {
    add_process(0, 5, 3);
    add_process(1, 4, 5);
    add_process(2, 6, 2);
    add_process(3, 3, 4);
    add_process(4, 2, 1);
    sort_processes();
    run_scheduler();
    print_results();
    return 0;
}