//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: detailed
// C CPU Scheduling Algorithms Example Program

#include <stdio.h>
#include <stdlib.h>

// Process structure
struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int waiting_time;
    int turnaround_time;
};

// Function to calculate waiting time
int calculateWaitingTime(struct Process *p) {
    return p->arrival_time + p->burst_time;
}

// Function to calculate turnaround time
int calculateTurnaroundTime(struct Process *p) {
    return p->waiting_time + p->burst_time;
}

// Function to sort processes by arrival time
void sortByArrivalTime(struct Process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].arrival_time > p[j + 1].arrival_time) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// Function to sort processes by priority
void sortByPriority(struct Process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].priority > p[j + 1].priority) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// Function to sort processes by burst time
void sortByBurstTime(struct Process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].burst_time > p[j + 1].burst_time) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// Function to sort processes by waiting time
void sortByWaitingTime(struct Process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].waiting_time > p[j + 1].waiting_time) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// Function to sort processes by turnaround time
void sortByTurnaroundTime(struct Process *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].turnaround_time > p[j + 1].turnaround_time) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

int main() {
    // Number of processes
    int n = 5;

    // Create an array of processes
    struct Process processes[n];

    // Initialize the processes
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        processes[i].arrival_time = i * 2;
        processes[i].burst_time = (i + 1) * 2;
        processes[i].priority = i;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    // Sort the processes by arrival time
    sortByArrivalTime(processes, n);

    // Sort the processes by priority
    sortByPriority(processes, n);

    // Sort the processes by burst time
    sortByBurstTime(processes, n);

    // Sort the processes by waiting time
    sortByWaitingTime(processes, n);

    // Sort the processes by turnaround time
    sortByTurnaroundTime(processes, n);

    // Print the processes
    for (int i = 0; i < n; i++) {
        printf("Process %d: Arrival Time = %d, Burst Time = %d, Priority = %d, Waiting Time = %d, Turnaround Time = %d\n",
               processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].priority, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}