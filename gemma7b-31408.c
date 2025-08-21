//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

struct Process {
    int process_id;
    char status;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
    int quantum;
};

void initialize_processes(struct Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].process_id = i + 1;
        processes[i].status = 'S';
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
        processes[i].burst_time = rand() % MAX_QUEUE_SIZE;
        processes[i].waiting_time = 0;
        processes[i].turn_around_time = 0;
        processes[i].quantum = rand() % 3;
    }
}

void simulate_round_robin(struct Process processes[], int num_processes) {
    int current_time = 0;
    int quantum_time = processes[0].quantum;

    while (!processes[num_processes - 1].status == 'F') {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].status == 'S' && processes[i].arrival_time <= current_time) {
                processes[i].status = 'R';
                current_time += processes[i].quantum;
                processes[i].waiting_time++;
                processes[i].quantum = rand() % 3;
            }
        }

        current_time++;
    }
}

int main() {
    struct Process processes[MAX_PROCESSES];
    initialize_processes(processes, MAX_PROCESSES);
    simulate_round_robin(processes, MAX_PROCESSES);

    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}