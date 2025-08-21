//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_QUEUE_SIZE 10

typedef struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void simulate_cpu_scheduling(Process processes[], int num_processes) {
    // Create a queue for ready processes
    int ready_queue[MAX_QUEUE_SIZE] = {0};

    // Initialize the clock
    int clock = 0;

    // Simulate the scheduling algorithm
    for (int i = 0; i < num_processes; i++) {
        // If the process is ready, add it to the queue
        if (processes[i].arrival_time <= clock) {
            ready_queue[processes[i].process_id] = 1;
        }

        // If the process is in the queue, execute it
        if (ready_queue[processes[i].process_id] && processes[i].burst_time > 0) {
            processes[i].burst_time--;
            clock++;

            // Update the waiting time and turn-around time
            processes[i].waiting_time++;
            processes[i].turn_around_time = clock - processes[i].arrival_time;
        }
    }

    // Print the results
    for (int i = 0; i < num_processes; i++) {
        printf("Process ID: %d, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turn-Around Time: %d\n",
               processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }
}

int main() {
    // Create an array of processes
    Process processes[MAX_PROCESSES] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 1, 0, 0}
    };

    // Simulate the CPU scheduling algorithm
    simulate_cpu_scheduling(processes, 5);

    return 0;
}