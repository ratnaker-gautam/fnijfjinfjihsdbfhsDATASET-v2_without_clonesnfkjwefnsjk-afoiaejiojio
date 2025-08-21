//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    char name[20];
    int arrival_time;
    int service_time;
    int remaining_time;
    int status;
} Process;

void roundrobin_scheduling(Process processes[], int num_processes) {
    int current_time = 0;
    int i = 0;
    int quantum = 5;

    while (!processes[i].status && current_time < processes[i].arrival_time) {
        current_time++;
    }

    while (processes[i].status || current_time < processes[i].arrival_time) {
        processes[i].remaining_time--;
        current_time++;

        if (processes[i].remaining_time == 0) {
            processes[i].status = 0;
            printf("Process %d completed at time %d\n", processes[i].process_id, current_time);
            i = (i + 1) % num_processes;
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    // Create a process
    processes[num_processes].process_id = num_processes + 1;
    strcpy(processes[num_processes].name, "Process A");
    processes[num_processes].arrival_time = 0;
    processes[num_processes].service_time = 8;
    processes[num_processes].remaining_time = processes[num_processes].service_time;
    processes[num_processes].status = 1;
    num_processes++;

    // Create another process
    processes[num_processes].process_id = num_processes + 1;
    strcpy(processes[num_processes].name, "Process B");
    processes[num_processes].arrival_time = 2;
    processes[num_processes].service_time = 10;
    processes[num_processes].remaining_time = processes[num_processes].service_time;
    processes[num_processes].status = 1;
    num_processes++;

    // Round Robin scheduling
    roundrobin_scheduling(processes, num_processes);

    return 0;
}