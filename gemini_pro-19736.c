//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority (higher number indicates higher priority)
} Process;

// Function to sort processes by arrival time
int compare_arrival(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;

    return pa->arrival - pb->arrival;
}

// Function to sort processes by priority
int compare_priority(const void *a, const void *b) {
    const Process *pa = (const Process *)a;
    const Process *pb = (const Process *)b;

    return pb->priority - pa->priority;
}

// Function to perform First-Come First-Served (FCFS) scheduling
void fcfs(Process processes[], int n) {
    // Sort processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival);

    // Initialize variables to track scheduling information
    int current_time = 0;
    int completed = 0;

    // Loop until all processes are completed
    while (completed < n) {
        // Find the next process that has arrived
        int next_process = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= current_time && processes[i].burst != 0) {
                next_process = i;
                break;
            }
        }

        // If no process has arrived yet, increase current time by 1
        if (next_process == -1) {
            current_time++;
            continue;
        }

        // Execute the next process
        processes[next_process].burst--;
        current_time++;

        // If the process has completed, update completed count
        if (processes[next_process].burst == 0) {
            completed++;
        }
    }

    // Calculate and print average waiting time and turnaround time
    float avg_waiting_time = 0.0;
    float avg_turnaround_time = 0.0;
    for (int i = 0; i < n; i++) {
        avg_waiting_time += (current_time - processes[i].arrival - processes[i].burst);
        avg_turnaround_time += (current_time - processes[i].arrival);
    }
    avg_waiting_time /= n;
    avg_turnaround_time /= n;

    printf("FCFS\n");
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

// Function to perform Shortest Job First (SJF) scheduling
void sjf(Process processes[], int n) {
    // Sort processes by burst time
    qsort(processes, n, sizeof(Process), compare_priority);

    // Initialize variables to track scheduling information
    int current_time = 0;
    int completed = 0;

    // Loop until all processes are completed
    while (completed < n) {
        // Find the next process with the shortest burst time
        int next_process = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= current_time && processes[i].burst != 0) {
                if (next_process == -1 || processes[i].burst < processes[next_process].burst) {
                    next_process = i;
                }
            }
        }

        // If no process has arrived yet, increase current time by 1
        if (next_process == -1) {
            current_time++;
            continue;
        }

        // Execute the next process
        processes[next_process].burst--;
        current_time++;

        // If the process has completed, update completed count
        if (processes[next_process].burst == 0) {
            completed++;
        }
    }

    // Calculate and print average waiting time and turnaround time
    float avg_waiting_time = 0.0;
    float avg_turnaround_time = 0.0;
    for (int i = 0; i < n; i++) {
        avg_waiting_time += (current_time - processes[i].arrival - processes[i].burst);
        avg_turnaround_time += (current_time - processes[i].arrival);
    }
    avg_waiting_time /= n;
    avg_turnaround_time /= n;

    printf("SJF\n");
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

// Function to perform Priority scheduling
void priority(Process processes[], int n) {
    // Sort processes by priority
    qsort(processes, n, sizeof(Process), compare_priority);

    // Initialize variables to track scheduling information
    int current_time = 0;
    int completed = 0;

    // Loop until all processes are completed
    while (completed < n) {
        // Find the next process with the highest priority
        int next_process = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= current_time && processes[i].burst != 0) {
                if (next_process == -1 || processes[i].priority > processes[next_process].priority) {
                    next_process = i;
                }
            }
        }

        // If no process has arrived yet, increase current time by 1
        if (next_process == -1) {
            current_time++;
            continue;
        }

        // Execute the next process
        processes[next_process].burst--;
        current_time++;

        // If the process has completed, update completed count
        if (processes[next_process].burst == 0) {
            completed++;
        }
    }

    // Calculate and print average waiting time and turnaround time
    float avg_waiting_time = 0.0;
    float avg_turnaround_time = 0.0;
    for (int i = 0; i < n; i++) {
        avg_waiting_time += (current_time - processes[i].arrival - processes[i].burst);
        avg_turnaround_time += (current_time - processes[i].arrival);
    }
    avg_waiting_time /= n;
    avg_turnaround_time /= n;

    printf("Priority\n");
    printf("Average waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_turnaround_time);
}

// Main function
int main() {
    // Create and initialize an array of processes
    Process processes[] = {
        {1, 0, 5, 1},
        {2, 2, 3, 3},
        {3, 4, 6, 2},
        {4, 6, 4, 4},
        {5, 8, 2, 1}
    };

    int n = sizeof(processes) / sizeof(processes[0]);

    // Perform FCFS scheduling
    fcfs(processes, n);

    // Perform SJF scheduling
    sjf(processes, n);

    // Perform Priority scheduling
    priority(processes, n);

    return 0;
}