//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    char status;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void initialize_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].status = 'S';
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
        processes[i].burst_time = rand() % MAX_QUEUE_SIZE;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

void simulate_cpu(Process *processes) {
    int time = 0;
    int quantum = 5;
    int current_process = 0;

    while (!processes[current_process].status == 'F') {
        time++;
        processes[current_process].waiting_time++;

        if (time - processes[current_process].arrival_time >= processes[current_process].burst_time) {
            processes[current_process].status = 'C';
            processes[current_process].turnaround_time = time - processes[current_process].arrival_time;
            current_process = (current_process + 1) % MAX_PROCESSES;
        }

        if (time % quantum == 0) {
            printf("Process %d is waiting...\n", processes[current_process].process_id);
        }
    }

    printf("All processes are finished.\n");
}

int main() {
    Process processes[MAX_PROCESSES];
    initialize_processes(processes);
    simulate_cpu(processes);

    return 0;
}