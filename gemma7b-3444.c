//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

typedef struct Process {
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_statistics(Process *processes) {
    int total_waiting_time = 0;
    int total_turn_around_time = 0;
    for (int i = 0; i < MAX_PROCESS; i++) {
        total_waiting_time += processes[i].waiting_time;
        total_turn_around_time += processes[i].turn_around_time;
    }

    printf("Total Waiting Time: %d\n", total_waiting_time);
    printf("Total Turn Around Time: %d\n", total_turn_around_time);
}

void simulate_cpu(Process *processes) {
    int current_time = 0;
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].waiting_time++;
        if (processes[i].burst_time > current_time) {
            current_time++;
            processes[i].waiting_time--;
        }
    }

    calculate_statistics(processes);
}

int main() {
    Process processes[MAX_PROCESS];
    for (int i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = i;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].turn_around_time = 0;
    }

    simulate_cpu(processes);

    return 0;
}