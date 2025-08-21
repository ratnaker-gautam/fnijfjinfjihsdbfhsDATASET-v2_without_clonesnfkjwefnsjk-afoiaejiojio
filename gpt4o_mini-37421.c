//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10

typedef struct {
    int id;             // Process ID
    int burst_time;    // Burst time of the process
    int arrival_time;  // Arrival time of the process
    int waiting_time;  // Waiting time
    int turnaround_time;// Turnaround time
} Process;

void calculate_waiting_time(Process proc[], int n, int wt[]) {
    wt[0] = 0; // First process has no waiting time
    for (int i = 1; i < n; i++) {
        wt[i] = proc[i-1].burst_time + wt[i - 1];
    }
}

void calculate_turnaround_time(Process proc[], int n, int wt[], int tat[]) {
    for (int i = 0; i < n; i++) {
        tat[i] = proc[i].burst_time + wt[i];
    }
}

void display_processes(Process proc[], int n) {
    printf("ID\tBurst Time\tArrival Time\tWaiting Time\tTurnaround Time\n");
    
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\n", 
                proc[i].id, 
                proc[i].burst_time, 
                proc[i].arrival_time, 
                proc[i].waiting_time, 
                proc[i].turnaround_time);
    }
}

void schedule_fcfs(Process proc[], int n) {
    int wt[MAX_PROCESSES], tat[MAX_PROCESSES];

    printf("The First-Come, First-Served Scheduling begins...\n");

    calculate_waiting_time(proc, n, wt);
    calculate_turnaround_time(proc, n, wt, tat);

    for (int i = 0; i < n; i++) {
        proc[i].waiting_time = wt[i];
        proc[i].turnaround_time = tat[i];
    }

    display_processes(proc, n);
}

int main() {
    printf("Sherlock Holmes is now solving the case of CPU Scheduling!\n");
    
    Process proc[MAX_PROCESSES];
    int n = 5; // Number of processes

    // Sample processes representing our suspects
    proc[0] = (Process) {1, 10, 0, 0, 0};
    proc[1] = (Process) {2, 5, 1, 0, 0};
    proc[2] = (Process) {3, 8, 2, 0, 0};
    proc[3] = (Process) {4, 6, 3, 0, 0};
    proc[4] = (Process) {5, 2, 4, 0, 0};

    printf("List of suspects (Processes) awaiting questioning (Scheduling):\n");
    display_processes(proc, n);
    
    // Employing the FCFS technique
    schedule_fcfs(proc, n);
    
    printf("\nThe investigation completed! The case of CPU Scheduling has been solved.\n");

    return 0;
}