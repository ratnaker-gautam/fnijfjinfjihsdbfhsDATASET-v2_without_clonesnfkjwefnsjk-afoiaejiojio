//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
};

int main() {

    // Create an array of processes
    struct process processes[MAX_PROCESS] = {
        {1, 0, 5, 0, 0, 0},
        {2, 2, 4, 0, 0, 0},
        {3, 4, 3, 0, 0, 0},
        {4, 6, 2, 0, 0, 0},
        {5, 8, 6, 0, 0, 0}
    };

    // Simulate the arrival of processes
    srand(time(NULL));
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].arrival_time = rand() % 10;
    }

    // Calculate the completion time for each process
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].completion_time = processes[i].arrival_time + processes[i].burst_time;
    }

    // Calculate the waiting time and turnaround time for each process
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].waiting_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }

    // Print the results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process %d:\n", processes[i].id);
        printf("Arrival time: %d\n", processes[i].arrival_time);
        printf("Burst time: %d\n", processes[i].burst_time);
        printf("Completion time: %d\n", processes[i].completion_time);
        printf("Waiting time: %d\n", processes[i].waiting_time);
        printf("Turnaround time: %d\n", processes[i].turnaround_time);
        printf("\n");
    }

    return 0;
}