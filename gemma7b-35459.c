//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    char name[20];
    int cpu_burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void roundRobin(Process processes[], int num_processes);

int main() {
    Process processes[MAX_PROCESS] = {
        {1, "A", 5, 0, 0},
        {2, "B", 8, 0, 0},
        {3, "C", 3, 0, 0},
        {4, "D", 6, 0, 0},
        {5, "E", 7, 0, 0}
    };

    roundRobin(processes, 5);

    printf("Process Scheduling Algorithm - Round Robin\n");
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Name: %s, CPU Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].name, processes[i].cpu_burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}

void roundRobin(Process processes[], int num_processes) {
    int current_process = 0;
    int quantum = 3;
    int i = 0;

    for (int time = 0; time < MAX_QUEUE_SIZE && processes[current_process].waiting_time > 0; time++) {
        processes[current_process].waiting_time--;
        processes[current_process].turn_around_time++;

        if (quantum == 0) {
            current_process = (current_process + 1) % num_processes;
            quantum = 3;
        }

        quantum--;
    }
}