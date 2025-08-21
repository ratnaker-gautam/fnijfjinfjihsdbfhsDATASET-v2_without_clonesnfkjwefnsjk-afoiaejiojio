//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSORS 4

typedef struct process {
    int id;
    int cpu_burst;
    int waiting_time;
    int turnaround_time;
} process;

void simulate_cpu_scheduling(process *processes, int num_processes) {
    int quantum = 0;
    int current_process = 0;
    int completed_processes = 0;

    // Allocate a circular queue for the ready queue
    int ready_queue[num_processes];
    ready_queue[0] = current_process;

    // Simulate the CPU scheduling algorithm
    while (!completed_processes) {
        // Increment the quantum
        quantum++;

        // If the quantum is greater than the CPU burst of the current process,
        // complete the process and move it to the completed processes queue
        if (quantum > processes[current_process].cpu_burst) {
            processes[current_process].waiting_time++;
            completed_processes++;
            current_process = ready_queue[0];
            quantum = 0;
        }

        // If the current process is not completed, move it to the end of the ready queue
        else {
            int i = 0;
            for (i = 0; i < num_processes; i++) {
                if (ready_queue[i] == current_process) {
                    int j = i;
                    for (i = i + 1; i < num_processes; i++) {
                        ready_queue[j] = ready_queue[i];
                        j++;
                    }
                    ready_queue[0] = current_process;
                    break;
                }
            }
        }
    }

    // Print the turnaround time for each process
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: Turnaround time = %d\n", processes[i].id, processes[i].turnaround_time);
    }
}

int main() {
    // Create an array of processes
    process processes[] = {
        {1, 5, 0, 0},
        {2, 3, 0, 0},
        {3, 8, 0, 0},
        {4, 2, 0, 0}
    };

    // Simulate the CPU scheduling algorithm
    simulate_cpu_scheduling(processes, 4);

    return 0;
}