//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PROCESS_COUNT 10
#define PROCESS_TIME 1000

typedef struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
} Process;

void print_processes(Process processes[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Process %d:\n", processes[i].pid);
        printf("\tArrival time: %d\n", processes[i].arrival_time);
        printf("\tBurst time: %d\n", processes[i].burst_time);
        printf("\tTurnaround time: %d\n", processes[i].turnaround_time);
        printf("\tWaiting time: %d\n", processes[i].waiting_time);
    }
}

void round_robin(Process processes[], int count, int time_slice) {
    int current_time = 0;
    int finished = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;

    while (finished < count) {
        for (int i = 0; i < count; i++) {
            if (processes[i].arrival_time <= current_time) {
                if (processes[i].burst_time <= time_slice) {
                    processes[i].turnaround_time = current_time + processes[i].burst_time;
                    processes[i].waiting_time = processes[i].turnaround_time - processes[i].arrival_time;
                    total_turnaround_time += processes[i].turnaround_time;
                    total_waiting_time += processes[i].waiting_time;
                    finished++;
                } else {
                    processes[i].burst_time -= time_slice;
                }
            }
        }
        current_time++;
    }

    printf("Round Robin Scheduling:\n");
    printf("Total turnaround time: %d\n", total_turnaround_time);
    printf("Total waiting time: %d\n", total_waiting_time);
}

int main() {
    srand(time(NULL));

    Process processes[PROCESS_COUNT];

    for (int i = 0; i < PROCESS_COUNT; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = rand() % PROCESS_TIME;
        processes[i].burst_time = rand() % (PROCESS_TIME - processes[i].arrival_time);
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
    }

    print_processes(processes, PROCESS_COUNT);

    round_robin(processes, PROCESS_COUNT, 2);

    return 0;
}