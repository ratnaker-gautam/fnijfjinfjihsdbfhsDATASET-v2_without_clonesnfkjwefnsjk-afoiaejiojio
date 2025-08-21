//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_PROCESSES];

void calculate_waiting_time(int process_id) {
    processes[process_id].waiting_time = 0;
    for (int i = 0; i < process_id; i++) {
        processes[i].waiting_time++;
    }
}

void calculate_turnaround_time(int process_id) {
    processes[process_id].turnaround_time = processes[process_id].execution_time + processes[process_id].waiting_time;
}

void simulate_cpu_scheduling() {
    int current_time = 0;
    int quantum = 5;
    int completed_processes = 0;

    while (!completed_processes) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].execution_time > 0) {
                processes[i].execution_time--;
                processes[i].waiting_time--;

                if (processes[i].execution_time == 0) {
                    completed_processes++;
                    calculate_waiting_time(i);
                    calculate_turnaround_time(i);
                }
            }
        }

        current_time++;

        if (current_time % quantum == 0) {
            printf("Time: %d\n", current_time);
            for (int i = 0; i < MAX_PROCESSES; i++) {
                printf("Process ID: %d, State: %s, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, "Running", processes[i].waiting_time, processes[i].turnaround_time);
            }
            printf("\n");
        }
    }
}

int main() {
    time_t t;
    srand(time(&t));

    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].execution_time = rand() % 5 + 1;
    }

    simulate_cpu_scheduling();

    return 0;
}