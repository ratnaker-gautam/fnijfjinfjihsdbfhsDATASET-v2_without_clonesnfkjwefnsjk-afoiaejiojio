//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Custom data structure for process
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int waiting_time;
    int turnaround_time;
    int completed;
} process;

// Function to compare processes by priority
int compare_by_priority(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->priority - p2->priority;
}

// Function to compare processes by arrival time
int compare_by_arrival_time(const void *a, const void *b) {
    process *p1 = (process *)a;
    process *p2 = (process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Function to simulate CPU scheduling
void *cpu_scheduling(void *args) {

    // Get the list of processes and the scheduling algorithm
    process *processes = (process *)args;
    char *scheduling_algorithm = (char *)((void **)args)[1];

    // Sort the processes by arrival time
    qsort(processes, 10, sizeof(process), compare_by_arrival_time);

    // Initialize the CPU scheduler
    int current_time = 0;
    int completed_count = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Loop until all processes are completed
    while (completed_count < 10) {

        // Find the next eligible process based on the scheduling algorithm
        int next_process_index = -1;
        if (strcmp(scheduling_algorithm, "FCFS") == 0) { // First-Come, First-Served
            for (int i = 0; i < 10; i++) {
                if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                    next_process_index = i;
                    break;
                }
            }
        } else if (strcmp(scheduling_algorithm, "SJF") == 0) { // Shortest Job First
            int min_remaining_time = 1000;
            for (int i = 0; i < 10; i++) {
                if (!processes[i].completed && processes[i].arrival_time <= current_time && processes[i].remaining_time < min_remaining_time) {
                    next_process_index = i;
                    min_remaining_time = processes[i].remaining_time;
                }
            }
        } else if (strcmp(scheduling_algorithm, "SRTF") == 0) { // Shortest Remaining Time First
            int min_remaining_time = 1000;
            for (int i = 0; i < 10; i++) {
                if (!processes[i].completed && processes[i].arrival_time <= current_time && processes[i].remaining_time < min_remaining_time) {
                    next_process_index = i;
                    min_remaining_time = processes[i].remaining_time;
                }
            }
        } else if (strcmp(scheduling_algorithm, "RR") == 0) { // Round Robin
            for (int i = 0; i < 10; i++) {
                if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                    next_process_index = i;
                    break;
                }
            }
        } else if (strcmp(scheduling_algorithm, "PRI") == 0) { // Priority
            qsort(processes, 10, sizeof(process), compare_by_priority);
            for (int i = 0; i < 10; i++) {
                if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                    next_process_index = i;
                    break;
                }
            }
        }

        // If no eligible process found, wait for one to arrive
        if (next_process_index == -1) {
            sleep(1);
            continue;
        }

        // Execute the next process
        process *next_process = &processes[next_process_index];
        next_process->remaining_time--;
        current_time++;

        // Update the waiting and turnaround times for the next process
        if (next_process->remaining_time == 0) {
            next_process->completed = 1;
            next_process->turnaround_time = current_time - next_process->arrival_time;
            next_process->waiting_time = next_process->turnaround_time - next_process->burst_time;
            completed_count++;
            total_waiting_time += next_process->waiting_time;
            total_turnaround_time += next_process->turnaround_time;
        }

        // Print the current state of the CPU scheduler
        printf("Current time: %d\n", current_time);
        for (int i = 0; i < 10; i++) {
            printf("Process %d: remaining time %d, waiting time %d, turnaround time %d\n", processes[i].pid, processes[i].remaining_time, processes[i].waiting_time, processes[i].turnaround_time);
        }
        printf("\n");
    }

    // Print the average waiting and turnaround times
    printf("Average waiting time: %.2f\n", (float)total_waiting_time / 10);
    printf("Average turnaround time: %.2f\n", (float)total_turnaround_time / 10);

    return NULL;
}

int main() {

    // Generate 10 random processes
    process processes[10];
    for (int i = 0; i < 10; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].priority = rand() % 10 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].completed = 0;
    }

    // Create a thread to simulate CPU scheduling
    pthread_t tid;
    pthread_create(&tid, NULL, cpu_scheduling, (void *)processes);

    // Wait for the thread to finish
    pthread_join(tid, NULL);

    return 0;
}