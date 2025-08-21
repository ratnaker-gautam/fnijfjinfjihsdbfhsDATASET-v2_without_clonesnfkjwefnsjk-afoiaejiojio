//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10

typedef struct {
    int id;             // Process ID
    int burst_time;    // Burst Time
    int arrival_time;  // Arrival Time
    int waiting_time;  // Waiting Time
    int turnaround_time;// Turnaround Time
} Process;

// Function to calculate waiting time and turnaround time
void calculateTimes(Process p[], int n) {
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    
    p[0].waiting_time = 0; // Waiting time for first process is 0
    for (int i = 1; i < n; i++) {
        p[i].waiting_time = p[i - 1].waiting_time + p[i - 1].burst_time;
    }

    for (int i = 0; i < n; i++) {
        p[i].turnaround_time = p[i].waiting_time + p[i].burst_time;
        total_waiting_time += p[i].waiting_time;
        total_turnaround_time += p[i].turnaround_time;
    }

    printf("Average Waiting Time: %.2f\n", (float)total_waiting_time / n);
    printf("Average Turnaround Time: %.2f\n", (float)total_turnaround_time / n);
}

// Function to sort processes based on arrival time
void sortProcesses(Process p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].arrival_time > p[j + 1].arrival_time) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// Function to implement First-Come, First-Served Scheduling
void fcfs(Process p[], int n) {
    printf("\nFCFS Scheduling:\n");
    sortProcesses(p, n);
    calculateTimes(p, n);
    
    printf("\nProcess ID\tBurst Time\tArrival Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", p[i].id, p[i].burst_time, p[i].arrival_time, p[i].waiting_time, p[i].turnaround_time);
    }
}

// Function to implement Round Robin Scheduling
void roundRobin(Process p[], int n, int quantum) {
    int remaining_time[MAX_PROCESSES];
    for (int i = 0; i < n; i++) {
        remaining_time[i] = p[i].burst_time;
    }

    int t = 0; // Current time
    while (1) {
        int done = 1; // Check if all processes are done
        for (int i = 0; i < n; i++) {
            if (remaining_time[i] > 0) {
                done = 0; // There is at least one process that is not done
                if (remaining_time[i] > quantum) {
                    t += quantum;
                    remaining_time[i] -= quantum;
                } else {
                    t += remaining_time[i];
                    p[i].waiting_time = t - p[i].burst_time - p[i].arrival_time;
                    remaining_time[i] = 0;
                }
            }
        }
        if (done) break; // All processes are complete
    }
    
    printf("\nRound Robin Scheduling (Quantum = %d):\n", quantum);
    calculateTimes(p, n);
    printf("\nProcess ID\tBurst Time\tArrival Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", p[i].id, p[i].burst_time, p[i].arrival_time, p[i].waiting_time, (p[i].waiting_time + p[i].burst_time));
    }
}

int main() {
    Process p[] = {
        {1, 10, 0},
        {2, 5, 1},
        {3, 8, 2},
    };

    int n = sizeof(p) / sizeof(p[0]);
    
    fcfs(p, n);
    
    Process p2[] = {
        {1, 10, 0},
        {2, 5, 1},
        {3, 8, 2},
    };

    roundRobin(p2, n, 3);
    
    return 0;
}