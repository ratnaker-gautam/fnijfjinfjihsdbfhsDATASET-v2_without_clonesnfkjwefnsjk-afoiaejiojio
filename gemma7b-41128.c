//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_SCHEDULE 20

typedef struct Process {
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turn_around_time;
} Process;

Process processes[MAX_PROCESS];
int schedule[MAX_SCHEDULE];

void calculate_waiting_time(int i) {
    processes[i].waiting_time = 0;
    for (int j = 0; j < i; j++) {
        processes[i].waiting_time += processes[j].cpu_burst;
    }
}

void calculate_turn_around_time(int i) {
    processes[i].turn_around_time = processes[i].cpu_burst + processes[i].waiting_time;
}

void schedule_process(int i) {
    schedule[i] = processes[i].pid;
}

void simulate_cpu(int quantum) {
    int i = 0;
    for (int time = 0; time < quantum; time++) {
        process_start();
        schedule_process(i);
        processes[i].cpu_burst--;
        if (processes[i].cpu_burst == 0) {
            calculate_waiting_time(i);
            calculate_turn_around_time(i);
            processes[i].waiting_time = 0;
            i++;
        }
    }
}

void process_start() {
    srand(time(NULL));
    int r = rand() % MAX_PROCESS;
    printf("Process %d started.\n", processes[r].pid);
}

int main() {
    // Create and initialize processes
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i + 1;
        sprintf(processes[i].name, "Process %d", processes[i].pid);
        processes[i].cpu_burst = rand() % 10 + 1;
    }

    // Calculate waiting and turn-around time
    for (int i = 0; i < MAX_PROCESS; i++) {
        calculate_waiting_time(i);
        calculate_turn_around_time(i);
    }

    // Schedule processes
    for (int i = 0; i < MAX_SCHEDULE; i++) {
        schedule_process(i);
    }

    // Simulate CPU
    simulate_cpu(10);

    // Print results
    for (int i = 0; i < MAX_PROCESS; i++) {
        printf("Process %d: Waiting Time = %d, Turn-around Time = %d\n", processes[i].pid, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}