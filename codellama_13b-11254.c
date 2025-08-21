//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: paranoid
/*
 * Paranoid CPU Scheduling Algorithm
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definition of the process structure
struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
};

// Function to calculate the total waiting time for all processes
int calculate_waiting_time(struct process *processes, int num_processes) {
    int total_waiting_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_waiting_time += processes[i].remaining_time;
    }
    return total_waiting_time;
}

// Function to calculate the total turnaround time for all processes
int calculate_turnaround_time(struct process *processes, int num_processes) {
    int total_turnaround_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_turnaround_time += processes[i].burst_time + processes[i].remaining_time;
    }
    return total_turnaround_time;
}

// Function to calculate the total response time for all processes
int calculate_response_time(struct process *processes, int num_processes) {
    int total_response_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_response_time += processes[i].burst_time - processes[i].remaining_time;
    }
    return total_response_time;
}

// Function to calculate the total completion time for all processes
int calculate_completion_time(struct process *processes, int num_processes) {
    int total_completion_time = 0;
    for (int i = 0; i < num_processes; i++) {
        total_completion_time += processes[i].burst_time + processes[i].remaining_time;
    }
    return total_completion_time;
}

// Function to print the statistics for all processes
void print_statistics(struct process *processes, int num_processes) {
    printf("Statistics:\n");
    printf("Waiting time: %d\n", calculate_waiting_time(processes, num_processes));
    printf("Turnaround time: %d\n", calculate_turnaround_time(processes, num_processes));
    printf("Response time: %d\n", calculate_response_time(processes, num_processes));
    printf("Completion time: %d\n", calculate_completion_time(processes, num_processes));
}

// Function to execute the paranoid CPU scheduling algorithm
void paranoid_cpu_scheduling(struct process *processes, int num_processes) {
    int i, j, k, total_time = 0;
    struct process temp;
    for (i = 0; i < num_processes; i++) {
        // Find the process with the highest priority
        int highest_priority = 0;
        int highest_priority_index = 0;
        for (j = 0; j < num_processes; j++) {
            if (processes[j].priority > highest_priority) {
                highest_priority = processes[j].priority;
                highest_priority_index = j;
            }
        }
        // Swap the process with the highest priority with the first process
        temp = processes[highest_priority_index];
        processes[highest_priority_index] = processes[i];
        processes[i] = temp;
        // Execute the process
        processes[i].remaining_time -= 1;
        total_time += 1;
        // If the process is finished, remove it from the list
        if (processes[i].remaining_time == 0) {
            for (k = i; k < num_processes - 1; k++) {
                processes[k] = processes[k + 1];
            }
            num_processes -= 1;
        }
    }
    // Print the statistics
    print_statistics(processes, num_processes);
}

int main() {
    // Create an array of processes
    struct process processes[5] = {
        {1, 0, 10, 1},
        {2, 2, 8, 2},
        {3, 3, 6, 3},
        {4, 4, 4, 4},
        {5, 6, 2, 5}
    };
    // Execute the paranoid CPU scheduling algorithm
    paranoid_cpu_scheduling(processes, 5);
    return 0;
}