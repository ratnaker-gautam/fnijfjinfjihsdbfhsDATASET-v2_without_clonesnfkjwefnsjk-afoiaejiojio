//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: immersive
// CPU Scheduling Algorithms Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_PROCESSES 5
#define PROCESS_NAME_LENGTH 10

// Process structure
typedef struct {
    char name[PROCESS_NAME_LENGTH];
    int arrival_time;
    int burst_time;
} Process;

// Function prototypes
void print_processes(Process* processes, int num_processes);
void print_gantt_chart(Process* processes, int num_processes);

// Main function
int main() {
    // Initialize processes
    Process processes[NUM_PROCESSES] = {
        {"P1", 0, 20},
        {"P2", 5, 30},
        {"P3", 10, 40},
        {"P4", 15, 20},
        {"P5", 20, 10}
    };

    // Print processes
    print_processes(processes, NUM_PROCESSES);

    // Print Gantt chart
    print_gantt_chart(processes, NUM_PROCESSES);

    return 0;
}

// Function to print processes
void print_processes(Process* processes, int num_processes) {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d, %d)\n", processes[i].name, processes[i].arrival_time, processes[i].burst_time);
    }
}

// Function to print Gantt chart
void print_gantt_chart(Process* processes, int num_processes) {
    printf("Gantt Chart:\n");
    int start_time = 0;
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d, %d)\n", processes[i].name, start_time, start_time + processes[i].burst_time);
        start_time += processes[i].burst_time;
    }
}