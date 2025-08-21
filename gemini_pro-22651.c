//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_PROCESSES 10
#define MAX_TIME 100

// Structure to represent a process
typedef struct Process {
    int pid;        // Process ID
    int arrival_time;  // Arrival time
    int burst_time;  // Burst time
    int priority;    // Priority
    int remaining_time;  // Remaining time
    bool finished;    // Whether the process has finished execution
} Process;

// Function to compare processes based on arrival time
int compare_arrival_time(const void *a, const void *b) {
    return ((Process *)a)->arrival_time - ((Process *)b)->arrival_time;
}

// Function to compare processes based on burst time
int compare_burst_time(const void *a, const void *b) {
    return ((Process *)a)->burst_time - ((Process *)b)->burst_time;
}

// Function to compare processes based on priority
int compare_priority(const void *a, const void *b) {
    return ((Process *)a)->priority - ((Process *)b)->priority;
}

// Function to find the waiting time for each process
void calculate_waiting_time(Process *processes, int n) {
    int total_waiting_time = 0;
    for (int i = 0; i < n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].finished = false;
    }

    int current_time = 0;
    while (true) {
        // Find the next process to execute
        int next_process = -1;
        for (int i = 0; i < n; i++) {
            if (!processes[i].finished && processes[i].arrival_time <= current_time) {
                if (next_process == -1 || processes[i].priority > processes[next_process].priority) {
                    next_process = i;
                }
            }
        }

        // If there are no more processes to execute, break out of the loop
        if (next_process == -1) {
            break;
        }

        // Execute the process
        processes[next_process].remaining_time--;
        current_time++;

        // If the process has finished execution, update the total waiting time
        if (processes[next_process].remaining_time == 0) {
            total_waiting_time += current_time - processes[next_process].burst_time - processes[next_process].arrival_time;
            processes[next_process].finished = true;
        }
    }

    // Calculate the average waiting time
    float average_waiting_time = (float)total_waiting_time / n;

    // Print the average waiting time
    printf("Average waiting time: %.2f ms\n", average_waiting_time);
}

// Driver code
int main() {
    // Create an array of processes
    Process processes[MAX_PROCESSES] = {
        {1, 0, 10, 1},
        {2, 2, 5, 2},
        {3, 4, 3, 3},
        {4, 6, 8, 4},
        {5, 8, 1, 5},
    };

    // Sort the processes by arrival time
    qsort(processes, MAX_PROCESSES, sizeof(Process), compare_arrival_time);

    // Calculate the waiting time for each process
    calculate_waiting_time(processes, MAX_PROCESSES);

    return 0;
}