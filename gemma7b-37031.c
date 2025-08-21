//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 5

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_waiting_time(Process *processes) {
    processes[0].waiting_time = 0;
    for (int i = 1; i < MAX_PROCESSES; i++) {
        processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].burst_time;
    }
}

void calculate_turn_around_time(Process *processes) {
    calculate_waiting_time(processes);
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    processes[0].process_id = 1;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;
    processes[1].process_id = 2;
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;
    processes[2].process_id = 3;
    processes[2].arrival_time = 3;
    processes[2].burst_time = 3;
    processes[3].process_id = 4;
    processes[3].arrival_time = 4;
    processes[3].burst_time = 2;
    processes[4].process_id = 5;
    processes[4].arrival_time = 5;
    processes[4].burst_time = 4;

    calculate_waiting_time(processes);
    calculate_turn_around_time(processes);

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurn Around Time\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}