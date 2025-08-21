//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: post-apocalyptic
// Welcome to the Wastelands, where CPU scheduling is a matter of survival.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The world is a harsh place, and processes are no exception.
typedef struct process {
    int pid;             // Process ID, assigned at birth.
    int arrival_time;    // When the process showed up at the wasteland bar.
    int burst_time;       // How much time the process needs to get wasted.
    int priority;         // The process's standing in the wasteland hierarchy.
    int remaining_time;   // How much time is left before the process is wasted.
} process;

// The wasteland is ruled by a ruthless scheduler.
typedef enum scheduler_algorithm {
    FCFS,          // First-Come, First-Served: The oldest process gets wasted first.
    SJF,           // Shortest Job First: The process with the shortest burst time gets wasted first.
    PRIORITY,      // Priority Scheduling: The process with the highest priority gets wasted first.
    RR             // Round Robin: Processes take turns getting wasted, in a fair and orderly fashion.
} scheduler_algorithm;

// The scheduler is a heartless overlord, controlling the fate of processes.
void schedule(process* processes, int num_processes, scheduler_algorithm algorithm) {
    int current_time = 0;
    int wasted_processes = 0;

    // Initialize the processes.
    for (int i = 0; i < num_processes; i++) {
        processes[i].remaining_time = processes[i].burst_time;
    }

    // The wasteland is a never-ending cycle of suffering and despair.
    while (wasted_processes < num_processes) {
        // Find the next process to waste.
        process* next_process = NULL;
        switch (algorithm) {
            case FCFS:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                        if (next_process == NULL || processes[i].arrival_time < next_process->arrival_time) {
                            next_process = &processes[i];
                        }
                    }
                }
                break;
            case SJF:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                        if (next_process == NULL || processes[i].remaining_time < next_process->remaining_time) {
                            next_process = &processes[i];
                        }
                    }
                }
                break;
            case PRIORITY:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                        if (next_process == NULL || processes[i].priority > next_process->priority) {
                            next_process = &processes[i];
                        }
                    }
                }
                break;
            case RR:
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                        next_process = &processes[i];
                        break;
                    }
                }
                break;
        }

        // If there's no process to waste, we're in a state of entropy.
        if (next_process == NULL) {
            current_time++;
            continue;
        }

        // Waste the process.
        next_process->remaining_time--;
        current_time++;

        // If the process is completely wasted, send it to the scrapyard.
        if (next_process->remaining_time == 0) {
            wasted_processes++;
            printf("Process %d wasted at time %d.\n", next_process->pid, current_time);
        }
    }

    // The wasteland is a desolate place, where even the strongest processes eventually succumb to the elements.
    printf("All processes wasted.\n");
}

// The wasteland is a dangerous place, and processes come in all shapes and sizes.
int main() {
    // Create a band of processes.
    process processes[] = {
        {1, 0, 5, 3},
        {2, 2, 3, 1},
        {3, 4, 4, 2},
        {4, 6, 2, 4},
        {5, 8, 1, 5},
    };

    // The wasteland is ruled by different scheduling algorithms.
    scheduler_algorithm algorithms[] = {
        FCFS,
        SJF,
        PRIORITY,
        RR
    };

    // Let the wasteland games begin!
    for (int i = 0; i < sizeof(algorithms) / sizeof(scheduler_algorithm); i++) {
        printf("Scheduling algorithm: %s\n", algorithms[i] == FCFS ? "FCFS" : algorithms[i] == SJF ? "SJF" : algorithms[i] == PRIORITY ? "PRIORITY" : "RR");
        schedule(processes, sizeof(processes) / sizeof(process), algorithms[i]);
        printf("\n");
    }

    // The wasteland is a harsh place, but it's also a place of opportunity.
    return 0;
}