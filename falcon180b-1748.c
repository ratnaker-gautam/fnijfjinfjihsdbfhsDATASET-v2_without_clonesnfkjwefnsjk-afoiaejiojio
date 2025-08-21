//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PRIORITY 100
#define TIME_QUANTUM 2

// Process structure
typedef struct {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int priority;
} Process;

// Function to compare the priority of two processes
int compare_priority(const void *a, const void *b) {
    Process *p1 = (Process *) a;
    Process *p2 = (Process *) b;
    return (p1->priority - p2->priority);
}

// Function to execute a process
void execute_process(Process *process) {
    printf("Executing process %d\n", process->id);
    sleep(process->burst_time / TIME_QUANTUM);
}

// Function to print the Gantt chart
void print_gantt_chart(Process *processes, int num_processes) {
    printf("Gantt chart:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: ", processes[i].id);
        for (int j = 0; j < processes[i].burst_time / TIME_QUANTUM; j++) {
            printf("X ");
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the processes
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    while (num_processes < MAX_PROCESSES) {
        int id = rand() % MAX_PROCESSES;
        int burst_time = rand() % MAX_PRIORITY;
        int priority = rand() % MAX_PRIORITY;
        if (num_processes == 0 || priority > processes[num_processes-1].priority) {
            num_processes++;
            processes[num_processes-1].id = id;
            processes[num_processes-1].burst_time = burst_time;
            processes[num_processes-1].priority = priority;
        }
    }

    // Sort the processes by priority
    qsort(processes, num_processes, sizeof(Process), compare_priority);

    // Execute the processes
    int current_time = 0;
    for (int i = 0; i < num_processes; i++) {
        current_time += processes[i].burst_time / TIME_QUANTUM;
        execute_process(&processes[i]);
    }

    // Print the Gantt chart
    print_gantt_chart(processes, num_processes);

    return 0;
}