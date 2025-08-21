//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MIN_PRIORITY 0
#define MAX_PRIORITY 9

typedef struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
    int waiting_time;
    int turnaround_time;
} Process;

void schedule(Process processes[], int num_processes) {
    Process current = processes[0];
    int time = 0;
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].arrival_time <= time) {
            if (processes[i].priority < current.priority ||
                (processes[i].priority == current.priority &&
                 processes[i].arrival_time < current.arrival_time)) {
                current = processes[i];
            }
            processes[i].waiting_time = time - current.arrival_time;
            time += current.burst_time;
            current.turnaround_time = time - current.arrival_time;
            current.remaining_time = 0;
        } else {
            time++;
        }
    }
}

int main() {
    srand(time(NULL));

    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        processes[num_processes].pid = num_processes + 1;
        processes[num_processes].arrival_time = rand() % 10 + 1;
        processes[num_processes].burst_time = rand() % 6 + 1;
        processes[num_processes].priority = rand() % 10 / 2;
        num_processes++;
    }

    schedule(processes, num_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: waiting time = %d, turnaround time = %d\n",
               processes[i].pid, processes[i].waiting_time,
               processes[i].turnaround_time);
    }

    return 0;
}