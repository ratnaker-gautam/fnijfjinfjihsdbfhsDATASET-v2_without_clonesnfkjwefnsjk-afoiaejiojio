//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct process {
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turn_around_time;
} process;

void calculate_waiting_time(process *p) {
    p->waiting_time = p->cpu_burst - 1;
}

void calculate_turn_around_time(process *p) {
    p->turn_around_time = p->waiting_time + p->cpu_burst;
}

void simulate_cpu(process *p) {
    printf("Process %d (%s) is running...\n", p->pid, p->name);
    sleep(p->cpu_burst);
    printf("Process %d (%s) has completed.\n", p->pid, p->name);
}

int main() {
    process processes[MAX_PROCESSES];

    // Create processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].cpu_burst = rand() % 5 + 1;
    }

    // Calculate waiting time and turn-around time
    for (int i = 0; i < MAX_PROCESSES; i++) {
        calculate_waiting_time(&processes[i]);
        calculate_turn_around_time(&processes[i]);
    }

    // Simulate CPU for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        simulate_cpu(&processes[i]);
    }

    // Print results
    printf("**Process Statistics:**\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Name: %s, CPU Burst: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].pid, processes[i].name, processes[i].cpu_burst, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}