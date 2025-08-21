//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct process {
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;

process processes[MAX_PROCESSES];

void roundRobin(int quantum) {
    int i = 0;
    processes[i].burst_time--;
    if (processes[i].burst_time == 0) {
        processes[i].waiting_time++;
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
        i = (i + 1) % MAX_PROCESSES;
    }
}

int main() {
    time_t tStart, tEnd;
    int i, quantum, total_time = 0;

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    quantum = rand() % MAX_QUEUE_SIZE + 1;

    tStart = time(NULL);

    while (!processes[0].turnaround_time) {
        roundRobin(quantum);
        total_time++;
    }

    tEnd = time(NULL);

    printf("Total time: %d\n", total_time);

    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d:\n", processes[i].pid);
        printf("Name: %s\n", processes[i].name);
        printf("Burst time: %d\n", processes[i].burst_time);
        printf("Waiting time: %d\n", processes[i].waiting_time);
        printf("Turnaround time: %d\n", processes[i].turnaround_time);
        printf("\n");
    }

    return 0;
}