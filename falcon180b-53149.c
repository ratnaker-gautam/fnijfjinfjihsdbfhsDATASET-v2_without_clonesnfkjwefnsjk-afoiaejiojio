//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_PRIORITY 10

// Define the structure of a process
struct process {
    int id;
    int burst_time;
    int priority;
    int waiting_time;
    int turnaround_time;
};

// Define the function to compare two processes based on their priority
int compare(const void *a, const void *b) {
    struct process *p1 = (struct process *)a;
    struct process *p2 = (struct process *)b;
    return p1->priority - p2->priority;
}

// Define the function to execute a process
void execute(struct process *p) {
    p->waiting_time = 0;
    p->turnaround_time = 0;
    printf("Process %d is executing\n", p->id);
    sleep(p->burst_time);
}

// Define the function to implement the Round Robin scheduling algorithm
void round_robin() {
    int quantum = 2;
    int current_time = 0;
    int completed_processes = 0;
    int i;

    // Initialize the array of processes
    struct process processes[MAX_PROCESS];
    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].id = i + 1;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].priority = rand() % MAX_PRIORITY + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    // Sort the array of processes based on their priority
    qsort(processes, MAX_PROCESS, sizeof(struct process), compare);

    // Execute each process based on the Round Robin scheduling algorithm
    while (completed_processes < MAX_PROCESS) {
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].waiting_time == 0 && processes[i].turnaround_time == 0) {
                if (processes[i].burst_time <= quantum) {
                    execute(&processes[i]);
                    processes[i].waiting_time = processes[i].burst_time;
                    processes[i].turnaround_time = processes[i].burst_time;
                    completed_processes++;
                } else {
                    execute(&processes[i]);
                    processes[i].waiting_time = quantum;
                    processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
                    current_time += quantum;
                }
            } else if (processes[i].waiting_time > 0) {
                processes[i].waiting_time--;
            } else if (processes[i].turnaround_time > 0) {
                processes[i].turnaround_time--;
            }
        }
    }

    printf("\nAll processes have been executed\n");
}

// Define the main function
int main() {
    srand(time(NULL));
    round_robin();
    return 0;
}