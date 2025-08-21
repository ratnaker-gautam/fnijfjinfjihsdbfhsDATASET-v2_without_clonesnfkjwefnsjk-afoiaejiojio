//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5
#define MAX_QUEUE 10

typedef struct Process {
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turn_around_time;
} Process;

void roundRobin(Process processes[], int n);

int main() {
    Process processes[MAX_PROCESS] = {
        {1, "A", 10, 0, 0},
        {2, "B", 5, 0, 0},
        {3, "C", 15, 0, 0},
        {4, "D", 8, 0, 0},
        {5, "E", 12, 0, 0}
    };

    roundRobin(processes, 5);

    printf("Process Scheduling Algorithm - Round Robin\n");
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process: %s, Turnaround Time: %d\n", processes[i].name, processes[i].turn_around_time);
    }

    return 0;
}

void roundRobin(Process processes[], int n) {
    int quantum = 2;
    int current_process = 0;
    int time_slice = 0;

    for (int i = 0; i < n; i++) {
        processes[i].waiting_time = processes[i].cpu_burst;
    }

    while (!processes[current_process].waiting_time) {
        time_slice++;
        processes[current_process].waiting_time--;
        current_process = (current_process + 1) % n;
    }

    for (int i = 0; i < n; i++) {
        processes[i].turn_around_time = time_slice - processes[i].waiting_time;
    }
}