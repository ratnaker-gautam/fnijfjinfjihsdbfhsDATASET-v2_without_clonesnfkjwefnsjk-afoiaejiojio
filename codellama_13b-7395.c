//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: introspective
// C CPU Scheduling Algorithm Example Program
// Introspective Style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for storing process information
struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int start_time;
    int end_time;
    int turnaround_time;
    int waiting_time;
};

// Function to calculate the turnaround time
void calculate_turnaround_time(struct process *p) {
    p->turnaround_time = p->end_time - p->arrival_time;
}

// Function to calculate the waiting time
void calculate_waiting_time(struct process *p) {
    p->waiting_time = p->turnaround_time - p->burst_time;
}

// Function to sort processes by priority
void sort_by_priority(struct process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].priority > p[j].priority) {
                struct process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

// Function to sort processes by arrival time
void sort_by_arrival_time(struct process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].arrival_time > p[j].arrival_time) {
                struct process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

// Function to print the results
void print_results(struct process *p, int n) {
    printf("Process ID\tArrival Time\tBurst Time\tPriority\tStart Time\tEnd Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", p[i].pid, p[i].arrival_time, p[i].burst_time, p[i].priority, p[i].start_time, p[i].end_time, p[i].turnaround_time, p[i].waiting_time);
    }
}

// Main function
int main() {
    // Initialize the processes
    struct process p[5];
    p[0].pid = 1;
    p[0].arrival_time = 0;
    p[0].burst_time = 8;
    p[0].priority = 2;
    p[1].pid = 2;
    p[1].arrival_time = 1;
    p[1].burst_time = 4;
    p[1].priority = 1;
    p[2].pid = 3;
    p[2].arrival_time = 2;
    p[2].burst_time = 6;
    p[2].priority = 0;
    p[3].pid = 4;
    p[3].arrival_time = 3;
    p[3].burst_time = 3;
    p[3].priority = 3;
    p[4].pid = 5;
    p[4].arrival_time = 4;
    p[4].burst_time = 7;
    p[4].priority = 4;

    // Sort the processes by priority
    sort_by_priority(p, 5);

    // Print the results
    print_results(p, 5);

    return 0;
}