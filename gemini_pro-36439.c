//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;             // Process ID
    int arrival_time;    // Arrival time
    int burst_time;      // Burst time
    int remaining_time;  // Remaining time
    int priority;        // Priority
} Process;

// Comparison function for arrival time
int compare_arrival_time(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;
    return pa->arrival_time - pb->arrival_time;
}

// Comparison function for priority
int compare_priority(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;
    return pa->priority - pb->priority;
}

// Function to find the waiting time for each process
void find_waiting_time(Process *processes, int n) {
    int current_time = 0;  // Current time
    int total_waiting_time = 0;  // Total waiting time

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Calculate the waiting time for each process
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        processes[i].remaining_time -= current_time - processes[i].arrival_time;
        current_time += processes[i].remaining_time;
        total_waiting_time += processes[i].remaining_time;
    }

    printf("Average waiting time: %f\n", (float)total_waiting_time / n);
}

// Function to find the turnaround time for each process
void find_turnaround_time(Process *processes, int n) {
    int current_time = 0;  // Current time
    int total_turnaround_time = 0;  // Total turnaround time

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Calculate the turnaround time for each process
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        processes[i].remaining_time -= current_time - processes[i].arrival_time;
        current_time += processes[i].remaining_time;
        processes[i].remaining_time = processes[i].burst_time;
        total_turnaround_time += current_time - processes[i].arrival_time;
    }

    printf("Average turnaround time: %f\n", (float)total_turnaround_time / n);
}

// Function to find the response time for each process
void find_response_time(Process *processes, int n) {
    int current_time = 0;  // Current time
    int total_response_time = 0;  // Total response time

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Calculate the response time for each process
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        total_response_time += current_time - processes[i].arrival_time;
        current_time += processes[i].remaining_time;
    }

    printf("Average response time: %f\n", (float)total_response_time / n);
}

// Function to print the Gantt chart
void print_gantt_chart(Process *processes, int n) {
    int current_time = 0;  // Current time

    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Print the Gantt chart
    printf("Gantt chart:\n");
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        printf("[%d-%d] P%d\n", current_time, current_time + processes[i].remaining_time, processes[i].pid);
        current_time += processes[i].remaining_time;
    }
}

// Main function
int main() {
    // Initialize the processes
    Process processes[] = {
        {1, 0, 5, 5, 1},
        {2, 1, 3, 3, 2},
        {3, 2, 4, 4, 3},
        {4, 3, 2, 2, 4},
        {5, 4, 1, 1, 5}
    };
    int n = sizeof(processes) / sizeof(processes[0]);

    // Find the waiting time for each process
    find_waiting_time(processes, n);

    // Find the turnaround time for each process
    find_turnaround_time(processes, n);

    // Find the response time for each process
    find_response_time(processes, n);

    // Print the Gantt chart
    print_gantt_chart(processes, n);

    return 0;
}