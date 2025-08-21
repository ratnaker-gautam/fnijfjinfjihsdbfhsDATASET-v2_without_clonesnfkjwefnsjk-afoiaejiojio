//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>

// Process Structure
typedef struct Process {
    int pid;        // Process ID
    int at;         // Arrival Time
    int bt;         // Burst Time
    int ct;         // Completion Time
    int tat;        // Turnaround Time
    int wt;         // Waiting Time
    int rt;         // Response Time
} Process;

// Comparator function for sorting processes by arrival time
int compare_arrival_time(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p1->at - p2->at;
}

// Comparator function for sorting processes by burst time
int compare_burst_time(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p1->bt - p2->bt;
}

// Function to calculate waiting time
void calculate_waiting_time(Process *processes, int n) {
    int current_time = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0) {
            processes[i].wt = 0;
        } else {
            processes[i].wt = current_time - processes[i].at;
        }
        current_time += processes[i].bt;
    }
}

// Function to calculate turnaround time
void calculate_turnaround_time(Process *processes, int n) {
    for (int i = 0; i < n; i++) {
        processes[i].tat = processes[i].ct - processes[i].at;
    }
}

// Function to calculate response time
void calculate_response_time(Process *processes, int n) {
    for (int i = 0; i < n; i++) {
        processes[i].rt = processes[i].wt;
    }
}

// Function to print the schedule
void print_schedule(Process *processes, int n) {
    printf("Process\tAT\tBT\tCT\tTAT\tWT\tRT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               processes[i].pid, processes[i].at, processes[i].bt, processes[i].ct,
               processes[i].tat, processes[i].wt, processes[i].rt);
    }
}

// Function to find the average waiting time
float average_waiting_time(Process *processes, int n) {
    int total_wt = 0;
    for (int i = 0; i < n; i++) {
        total_wt += processes[i].wt;
    }
    return (float)total_wt / n;
}

// Function to find the average turnaround time
float average_turnaround_time(Process *processes, int n) {
    int total_tat = 0;
    for (int i = 0; i < n; i++) {
        total_tat += processes[i].tat;
    }
    return (float)total_tat / n;
}

// Function to find the average response time
float average_response_time(Process *processes, int n) {
    int total_rt = 0;
    for (int i = 0; i < n; i++) {
        total_rt += processes[i].rt;
    }
    return (float)total_rt / n;
}

// Function to simulate the First-Come First-Served (FCFS) scheduling algorithm
void fcfs(Process *processes, int n) {
    // Sort the processes by arrival time
    qsort(processes, n, sizeof(Process), compare_arrival_time);

    // Calculate the waiting time, turnaround time, and response time
    calculate_waiting_time(processes, n);
    calculate_turnaround_time(processes, n);
    calculate_response_time(processes, n);

    // Print the schedule
    print_schedule(processes, n);
}

// Function to simulate the Shortest Job First (SJF) scheduling algorithm
void sjf(Process *processes, int n) {
    // Sort the processes by burst time
    qsort(processes, n, sizeof(Process), compare_burst_time);

    // Calculate the waiting time, turnaround time, and response time
    calculate_waiting_time(processes, n);
    calculate_turnaround_time(processes, n);
    calculate_response_time(processes, n);

    // Print the schedule
    print_schedule(processes, n);
}

// Main function
int main() {
    // Create a set of processes
    Process processes[] = {
        {1, 0, 5},
        {2, 3, 2},
        {3, 6, 4},
        {4, 8, 6},
        {5, 10, 3}
    };

    int n = sizeof(processes) / sizeof(processes[0]);

    // Simulate the FCFS scheduling algorithm
    fcfs(processes, n);

    // Print a newline
    printf("\n");

    // Simulate the SJF scheduling algorithm
    sjf(processes, n);

    return 0;
}