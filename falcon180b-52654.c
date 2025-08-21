//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_PRIORITY 10
#define MAX_TIME_QUANTA 100

typedef struct process {
    int id;
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int burst_time;
    int remaining_burst_time;
    int start_time;
    int end_time;
} Process;

void initialize_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i;
        processes[i].priority = rand() % MAX_PRIORITY;
        processes[i].burst_time = rand() % MAX_TIME_QUANTA;
        processes[i].remaining_burst_time = processes[i].burst_time;
        processes[i].start_time = 0;
        processes[i].end_time = 0;
    }
}

void print_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: %s, Priority: %d, Burst Time: %d, Remaining Burst Time: %d\n",
               processes[i].id, processes[i].name, processes[i].priority, processes[i].burst_time,
               processes[i].remaining_burst_time);
    }
}

void execute_processes(Process processes[], int num_processes) {
    int current_time = 0;
    while (current_time < MAX_TIME_QUANTA) {
        int shortest_remaining_burst_time = MAX_TIME_QUANTA;
        int shortest_process_index = -1;
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].remaining_burst_time > 0 &&
                processes[i].remaining_burst_time <= shortest_remaining_burst_time) {
                shortest_remaining_burst_time = processes[i].remaining_burst_time;
                shortest_process_index = i;
            }
        }
        if (shortest_process_index!= -1) {
            current_time += shortest_remaining_burst_time;
            processes[shortest_process_index].remaining_burst_time -= shortest_remaining_burst_time;
        } else {
            current_time++;
        }
    }
}

int main() {
    srand(time(NULL));

    Process processes[MAX_PROCESSES];
    int num_processes = 10;
    initialize_processes(processes, num_processes);
    print_processes(processes, num_processes);

    execute_processes(processes, num_processes);

    return 0;
}