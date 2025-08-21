//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct Process {
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
    int status;
};

void roundRobin(struct Process processes[], int n);

int main() {
    struct Process processes[MAX_PROCESS];

    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].cpu_burst = rand() % 10 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].status = 0;
    }

    roundRobin(processes, MAX_PROCESS);

    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process ID: %d, Name: %s, CPU Burst: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].pid, processes[i].name, processes[i].cpu_burst, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}

void roundRobin(struct Process processes[], int n) {
    int current_process = 0;
    int time_quantum = 5;

    while (!processes[n - 1].status) {
        processes[current_process].waiting_time++;

        if (processes[current_process].cpu_burst > 0) {
            processes[current_process].cpu_burst--;
        } else {
            processes[current_process].status = 1;
            current_process = (current_process + 1) % n;
        }

        time_quantum--;

        if (time_quantum == 0) {
            time_quantum = 5;
        }
    }
}