//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Define the process structure
typedef struct process {
    int pid;            // Process ID
    int arrival_time;   // Arrival time
    int burst_time;     // Burst time
    int priority;       // Priority
} process;

// Define the CPU scheduling algorithm types
typedef enum {
    FCFS,               // First-Come First-Serve
    SJF,                // Shortest Job First
    RR,                 // Round Robin
    PRIORITY            // Priority
} algorithm_type;

// Function to compare processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Function to compare processes by burst time
int compare_burst_time(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->burst_time - p2->burst_time;
}

// Function to compare processes by priority
int compare_priority(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->priority - p2->priority;
}

// Function to execute the CPU scheduling algorithm
void execute_algorithm(process *processes, int num_processes, algorithm_type algorithm) {
    // Initialize the variables
    int time = 0;
    int completed = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;

    // Sort the processes by arrival time
    qsort(processes, num_processes, sizeof(process), compare_arrival_time);

    // Execute the algorithm
    while (completed < num_processes) {
        // Get the next process to execute
        int next_process = -1;
        switch (algorithm) {
            case FCFS:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= time && processes[i].burst_time > 0) {
                        next_process = i;
                        break;
                    }
                }
                break;
            case SJF:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= time && processes[i].burst_time > 0 && (next_process == -1 || processes[i].burst_time < processes[next_process].burst_time)) {
                        next_process = i;
                    }
                }
                break;
            case RR:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= time && processes[i].burst_time > 0) {
                        next_process = i;
                        break;
                    }
                }
                break;
            case PRIORITY:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= time && processes[i].burst_time > 0 && (next_process == -1 || processes[i].priority < processes[next_process].priority)) {
                        next_process = i;
                    }
                }
                break;
        }

        // If there is no process to execute, increment the time and continue
        if (next_process == -1) {
            time++;
            continue;
        }

        // Execute the process
        processes[next_process].burst_time--;

        // If the process has finished executing, update the variables
        if (processes[next_process].burst_time == 0) {
            completed++;
            total_turnaround_time += time - processes[next_process].arrival_time + 1;
            total_waiting_time += time - processes[next_process].arrival_time - processes[next_process].burst_time;
        }

        // Increment the time
        time++;
    }

    // Print the results
    printf("Algorithm: %s\n", algorithm == FCFS ? "FCFS" : algorithm == SJF ? "SJF" : algorithm == RR ? "RR" : "PRIORITY");
    printf("Average Turnaround Time: %.2f\n", (float)total_turnaround_time / num_processes);
    printf("Average Waiting Time: %.2f\n", (float)total_waiting_time / num_processes);
}

// Main function
int main() {
    // Initialize the processes
    process processes[] = {
        {1, 0, 5, 2},
        {2, 1, 4, 3},
        {3, 2, 2, 1},
        {4, 3, 3, 4}
    };

    // Get the number of processes
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Execute each algorithm
    execute_algorithm(processes, num_processes, FCFS);
    execute_algorithm(processes, num_processes, SJF);
    execute_algorithm(processes, num_processes, RR);
    execute_algorithm(processes, num_processes, PRIORITY);

    return 0;
}