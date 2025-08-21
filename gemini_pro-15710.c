//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

// Process structure
typedef struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
} Process;

// Comparison function for sorting processes based on arrival time
int compare_arrival_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->arrival_time - p2->arrival_time;
}

// Comparison function for sorting processes based on remaining time
int compare_remaining_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    return p1->remaining_time - p2->remaining_time;
}

// FCFS (First-Come First-Served) scheduling algorithm
void fcfs(Process *processes, int n) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes based on arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Calculate waiting and turnaround times for each process
    for (int i = 0; i < n; i++) {
        // Waiting time
        processes[i].remaining_time = processes[i].burst_time;
        if (current_time < processes[i].arrival_time) {
            processes[i].remaining_time -= processes[i].arrival_time - current_time;
        }
        total_waiting_time += processes[i].remaining_time;

        // Turnaround time
        total_turnaround_time += processes[i].burst_time + processes[i].remaining_time;

        // Update current time
        current_time += processes[i].burst_time;
    }

    // Print results
    printf("FCFS\n");
    printf("Process\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].remaining_time, processes[i].burst_time + processes[i].remaining_time);
    }
    printf("Average Waiting Time: %.2f\n", (double)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_turnaround_time / n);
}

// SJF (Shortest Job First) scheduling algorithm
void sjf(Process *processes, int n) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Sort processes based on burst time
    qsort(processes, n, sizeof(Process), compare_remaining_time);

    // Calculate waiting and turnaround times for each process
    for (int i = 0; i < n; i++) {
        // Waiting time
        if (current_time < processes[i].arrival_time) {
            processes[i].remaining_time -= processes[i].arrival_time - current_time;
        }
        total_waiting_time += processes[i].remaining_time;

        // Turnaround time
        total_turnaround_time += processes[i].burst_time + processes[i].remaining_time;

        // Update current time
        current_time += processes[i].burst_time;
    }

    // Print results
    printf("SJF\n");
    printf("Process\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].remaining_time, processes[i].burst_time + processes[i].remaining_time);
    }
    printf("Average Waiting Time: %.2f\n", (double)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_turnaround_time / n);
}

// RR (Round Robin) scheduling algorithm
void rr(Process *processes, int n, int quantum) {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    // Create a queue to store the processes
    int queue[n];
    int front = 0;
    int rear = -1;

    // While there are processes left to execute
    while (front <= rear) {
        // If the current process has remaining time, execute it
        if (processes[queue[front]].remaining_time > 0) {
            // Execute the process for the quantum time
            processes[queue[front]].remaining_time -= quantum;

            // If the process has finished executing, remove it from the queue
            if (processes[queue[front]].remaining_time <= 0) {
                rear--;
                front++;
            }
            // Otherwise, move the process to the back of the queue
            else {
                int temp = queue[front];
                queue[front] = queue[rear];
                queue[rear] = temp;
                rear--;
                front++;
            }
        }
        // If the current process has no remaining time, move it to the back of the queue
        else {
            int temp = queue[front];
            queue[front] = queue[rear];
            queue[rear] = temp;
            rear--;
            front++;
        }

        // Update current time
        current_time += quantum;
    }

    // Calculate waiting and turnaround times for each process
    for (int i = 0; i < n; i++) {
        // Waiting time
        total_waiting_time += current_time - processes[i].arrival_time - processes[i].burst_time;

        // Turnaround time
        total_turnaround_time += current_time - processes[i].arrival_time;
    }

    // Print results
    printf("RR (Quantum = %d)\n", quantum);
    printf("Process\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, current_time - processes[i].arrival_time - processes[i].burst_time, current_time - processes[i].arrival_time);
    }
    printf("Average Waiting Time: %.2f\n", (double)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_turnaround_time / n);
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5},
        {2, 1, 3},
        {3, 2, 4},
        {4, 4, 2},
        {5, 5, 1}
    };
    int n = sizeof(processes) / sizeof(Process);

    // Run the FCFS, SJF, and RR scheduling algorithms
    fcfs(processes, n);
    printf("\n");
    sjf(processes, n);
    printf("\n");
    rr(processes, n, 2);
    printf("\n");
    rr(processes, n, 4);

    return 0;
}