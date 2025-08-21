//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Our very own cheerful CPU scheduling algorithms!

// Process data structure
typedef struct {
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
} Process;

// Scheduling algorithm types
typedef enum {
    FCFS,
    SJF,
    RR
} Algorithm;

// Function to get a random number between min and max
int get_random(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to compare processes by arrival time
int compare_by_arrival_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Function to compare processes by remaining time
int compare_by_remaining_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->remaining_time - p2->remaining_time;
}

// First-Come First-Served (FCFS) scheduling algorithm
void fcfs(Process *processes, int num_processes) {
    // Sort processes by arrival time
    qsort(processes, num_processes, sizeof(Process), compare_by_arrival_time);

    // Initialize time variables
    int time = 0;
    int total_completion_time = 0;

    // Execute processes one by one
    for (int i = 0; i < num_processes; i++) {
        // Update time
        time += processes[i].burst_time;

        // Set process completion time
        processes[i].completion_time = time;

        // Update total completion time
        total_completion_time += processes[i].completion_time;
    }

    // Calculate average completion time
    float avg_completion_time = (float)total_completion_time / num_processes;

    // Print results
    printf("FCFS Results:\n");
    printf("Average completion time: %.2f\n", avg_completion_time);
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d:\n", i + 1);
        printf("Completion time: %d\n", processes[i].completion_time);
    }
}

// Shortest Job First (SJF) scheduling algorithm
void sjf(Process *processes, int num_processes) {
    // Sort processes by burst time
    qsort(processes, num_processes, sizeof(Process), compare_by_remaining_time);

    // Initialize time variables
    int time = 0;
    int total_completion_time = 0;

    // Execute processes one by one
    for (int i = 0; i < num_processes; i++) {
        // Update time
        time += processes[i].burst_time;

        // Set process completion time
        processes[i].completion_time = time;

        // Update total completion time
        total_completion_time += processes[i].completion_time;
    }

    // Calculate average completion time
    float avg_completion_time = (float)total_completion_time / num_processes;

    // Print results
    printf("SJF Results:\n");
    printf("Average completion time: %.2f\n", avg_completion_time);
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d:\n", i + 1);
        printf("Completion time: %d\n", processes[i].completion_time);
    }
}

// Round Robin (RR) scheduling algorithm
void rr(Process *processes, int num_processes, int quantum) {
    // Create a queue to store processes
    int queue[num_processes];

    // Initialize time variables
    int time = 0;
    int total_completion_time = 0;

    // Add all processes to the queue
    for (int i = 0; i < num_processes; i++) {
        queue[i] = i;
    }

    // Execute processes using RR
    while (!queue[0]) { // While the queue is not empty

        // Get the next process in the queue
        int process = queue[0];

        // Update time
        time += quantum;

        // If the process has finished, set its completion time and remove it from the queue
        if (processes[process].remaining_time <= quantum) {
            processes[process].completion_time = time;
            total_completion_time += processes[process].completion_time;
            for (int i = 0; i < num_processes - 1; i++) {
                queue[i] = queue[i + 1];
            }
            num_processes--;
        } else { // Otherwise, update its remaining time and move it to the end of the queue
            processes[process].remaining_time -= quantum;
            for (int i = 0; i < num_processes - 1; i++) {
                queue[i] = queue[i + 1];
            }
            queue[num_processes - 1] = process;
        }
    }

    // Calculate average completion time
    float avg_completion_time = (float)total_completion_time / num_processes;

    // Print results
    printf("RR Results:\n");
    printf("Average completion time: %.2f\n", avg_completion_time);
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d:\n", i + 1);
        printf("Completion time: %d\n", processes[i].completion_time);
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Create an array of processes
    Process processes[10];

    // Initialize process data
    for (int i = 0; i < 10; i++) {
        processes[i].arrival_time = get_random(0, 10);
        processes[i].burst_time = get_random(1, 10);
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].completion_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
    }

    // Run CPU scheduling algorithms
    fcfs(processes, 10);
    sjf(processes, 10);
    rr(processes, 10, 2);

    return 0;
}