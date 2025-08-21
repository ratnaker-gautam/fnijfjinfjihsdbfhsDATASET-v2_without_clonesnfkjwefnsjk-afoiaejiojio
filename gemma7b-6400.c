//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

// Define a process structure
typedef struct process {
    int process_id;
    char name[20];
    int arrival_time;
    int service_time;
    int completion_time;
    int waiting_time;
} process;

// Function to compare processes based on arrival time
int compare(process* a, process* b) {
    return a->arrival_time - b->arrival_time;
}

// Function to calculate completion time and waiting time
void calculate_completion_and_waiting_time(process* p) {
    p->completion_time = p->arrival_time + p->service_time;
    p->waiting_time = p->completion_time - p->arrival_time;
}

// Main function
int main() {
    // Create an array of processes
    process processes[MAX_PROCESSES];

    // Initialize the processes
    processes[0].process_id = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].arrival_time = 0;
    processes[0].service_time = 5;

    processes[1].process_id = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].arrival_time = 2;
    processes[1].service_time = 3;

    processes[2].process_id = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].arrival_time = 4;
    processes[2].service_time = 4;

    processes[3].process_id = 4;
    strcpy(processes[3].name, "Process D");
    processes[3].arrival_time = 6;
    processes[3].service_time = 2;

    processes[4].process_id = 5;
    strcpy(processes[4].name, "Process E");
    processes[4].arrival_time = 8;
    processes[4].service_time = 3;

    // Sort the processes based on arrival time
    qsort(processes, MAX_PROCESSES, sizeof(process), compare);

    // Calculate completion time and waiting time for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        calculate_completion_and_waiting_time(&processes[i]);
    }

    // Print the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Name: %s, Arrival Time: %d, Service Time: %d, Completion Time: %d, Waiting Time: %d\n", processes[i].process_id, processes[i].name, processes[i].arrival_time, processes[i].service_time, processes[i].completion_time, processes[i].waiting_time);
    }

    return 0;
}