//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: future-proof
/*
 * CPU Scheduling Algorithm Example Program
 * Future-proof style
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_PROCESSES 10
#define MAX_TIME 1000
#define MAX_PRIORITY 10

typedef struct {
    int id;
    int arrival_time;
    int burst_time;
    int priority;
    bool is_finished;
} Process;

void print_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: {id: %d, arrival_time: %d, burst_time: %d, priority: %d, is_finished: %s}\n",
               i, processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].priority,
               processes[i].is_finished ? "true" : "false");
    }
}

void run_round_robin(Process processes[], int num_processes, int time_quantum) {
    int current_time = 0;
    int total_burst_time = 0;
    int finished_processes = 0;

    while (finished_processes < num_processes) {
        // Check if any processes are ready to run
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && !processes[i].is_finished) {
                // Run the process for the specified time quantum
                processes[i].is_finished = true;
                total_burst_time += time_quantum;
                current_time += time_quantum;
                finished_processes++;
            }
        }
    }

    printf("Total burst time: %d\n", total_burst_time);
}

void run_priority_scheduling(Process processes[], int num_processes) {
    int current_time = 0;
    int total_burst_time = 0;
    int finished_processes = 0;

    while (finished_processes < num_processes) {
        // Check if any processes are ready to run
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && !processes[i].is_finished) {
                // Run the process for its burst time
                processes[i].is_finished = true;
                total_burst_time += processes[i].burst_time;
                current_time += processes[i].burst_time;
                finished_processes++;
            }
        }
    }

    printf("Total burst time: %d\n", total_burst_time);
}

int main() {
    // Initialize processes
    Process processes[NUM_PROCESSES] = {
        {1, 0, 100, 5, false},
        {2, 10, 200, 2, false},
        {3, 50, 300, 8, false},
        {4, 20, 400, 6, false},
        {5, 30, 500, 4, false},
        {6, 40, 600, 3, false},
        {7, 60, 700, 7, false},
        {8, 70, 800, 9, false},
        {9, 80, 900, 10, false},
        {10, 90, 1000, 1, false}
    };

    // Run round-robin scheduling algorithm with a time quantum of 50
    run_round_robin(processes, NUM_PROCESSES, 50);

    // Run priority scheduling algorithm
    run_priority_scheduling(processes, NUM_PROCESSES);

    return 0;
}