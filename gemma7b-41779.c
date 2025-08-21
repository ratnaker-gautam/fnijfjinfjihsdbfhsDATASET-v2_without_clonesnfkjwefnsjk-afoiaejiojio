//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: excited
#include <stdlib.h>
#include <stdio.h>

#define MAX_PROCESS 5
#define MAX_QUEUE 10

typedef struct Process {
    int process_id;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
} Process;

void roundRobin(Process processes[], int num_processes) {
    int current_process = 0;
    int quantum = 5;

    while (num_processes) {
        for (int i = 0; i < num_processes; i++) {
            processes[i].waiting_time++;

            if (processes[i].cpu_burst == 0) {
                processes[i].turnaround_time = processes[i].waiting_time + processes[i].cpu_burst;
                num_processes--;
            } else if (processes[current_process].cpu_burst > 0) {
                processes[current_process].cpu_burst--;
                processes[current_process].waiting_time--;
            }

            current_process = (current_process + 1) % num_processes;
        }

        printf("Time Slice Complete!\n");
    }
}

int main() {
    Process processes[MAX_PROCESS] = {
        {1, "A", 8, 0, 0},
        {2, "B", 6, 0, 0},
        {3, "C", 10, 0, 0},
        {4, "D", 4, 0, 0},
        {5, "E", 2, 0, 0}
    };

    roundRobin(processes, 5);

    return 0;
}