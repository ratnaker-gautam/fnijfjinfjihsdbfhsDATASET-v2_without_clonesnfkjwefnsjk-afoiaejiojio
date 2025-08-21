//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

// Define a structure to store process information
typedef struct process {
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turn_around_time;
} process;

// Function to compare processes based on arrival time
int compare(process *a, process *b) {
    return a->arrival_time - b->arrival_time;
}

// Function to calculate waiting time and turn-around time
void calculate_times(process *p) {
    p->waiting_time = p->arrival_time - p->execution_time;
    p->turn_around_time = p->waiting_time + p->execution_time;
}

int main() {
    // Create an array of processes
    process processes[MAX_PROCESSES];

    // Initialize the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].execution_time = rand() % 5;
    }

    // Sort the processes based on arrival time
    qsort(processes, MAX_PROCESSES, sizeof(process), compare);

    // Calculate waiting time and turn-around time for each process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        calculate_times(&processes[i]);
    }

    // Print the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process ID: %d, Arrival Time: %d, Execution Time: %d, Waiting Time: %d, Turn-around Time: %d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}