//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#define MAX_PROCESS 5
#define TRUE 1
#define FALSE 0

typedef struct Process {
    int id;
    int arrival_time;
    int burst_time;
    int priority;
    int waiting_time;
    int turnaround_time;
    int remaining_burst_time;
} process;

void create_process(process *processes, int size);
void round_robin_scheduling(process *processes, int size, int quantum);
void print_process_info(process *processes, int size);

int main() {
    int size = MAX_PROCESS;
    process processes[size];
    int quantum = 2;

    create_process(processes, size);
    round_robin_scheduling(processes, size, quantum);
    print_process_info(processes, size);

    return 0;
}

void create_process(process *processes, int size) {
    int i;
    for (i = 0; i < size; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = i * 2;
        processes[i].burst_time = 5 + rand() % 5;
        processes[i].priority = rand() % 3;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].remaining_burst_time = processes[i].burst_time;
    }
}

void round_robin_scheduling(process *processes, int size, int quantum) {
    int time = 0;
    int counter = 0;
    int completed = 0;
    int i = 0;

    while (completed < size) {
        for (i = 0; i < size; i++) {
            if (processes[i].arrival_time <= time && processes[i].remaining_burst_time > 0) {
                if (processes[counter].remaining_burst_time == 0) {
                    counter++;
                    continue;
                }

                if (processes[i].burst_time <= quantum && processes[i].remaining_burst_time < processes[i].burst_time) {
                    processes[i].burst_time -= quantum;
                    processes[i].remaining_burst_time = 0;
                    processes[i].turnaround_time = time + processes[i].burst_time;
                    processes[i].waiting_time = processes[i].turnaround_time - processes[i].arrival_time;
                    completed++;
                } else {
                    processes[i].remaining_burst_time -= quantum;
                    time += quantum;
                }
            } else {
                time++;
            }

            if (completed == size)
                break;
        }

        if (completed == size)
            break;

        counter = (counter + 1) % size;
    }
}

void print_process_info(process *processes, int size) {
    int i;
    printf("\nProcess ID | Arrival Time | Burst Time | Priority | Waiting Time | Turnaround Time\n");
    for (i = 0; i < size; i++) {
        printf("%d | %d | %d | %d | %d | %d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].priority, processes[i].waiting_time, processes[i].turnaround_time);
    }
}