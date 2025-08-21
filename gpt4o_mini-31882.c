//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_PRIORITY 5

typedef struct {
    int id;
    int priority;
    int execution_time; // in milliseconds
    int waiting_time; // in milliseconds
    int turnaround_time; // in milliseconds
} Process;

Process processes[MAX_PROCESSES];
int process_count;

void initialize_processes() {
    srand(time(NULL));
    process_count = rand() % (MAX_PROCESSES - 1) + 1; // Random number of processes between 1 and MAX_PROCESSES
    for (int i = 0; i < process_count; i++) {
        processes[i].id = i + 1;
        processes[i].priority = rand() % MAX_PRIORITY + 1; // Priority between 1 and MAX_PRIORITY
        processes[i].execution_time = rand() % 100 + 50; // Execution time between 50ms and 150ms
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

void display_processes() {
    printf("Process ID\tPriority\tExecution Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < process_count; i++) {
        printf("%d\t\t%d\t\t%dms\t\t%dms\t\t%dms\n", 
               processes[i].id, processes[i].priority, processes[i].execution_time, 
               processes[i].waiting_time, processes[i].turnaround_time);
    }
}

void optimize_schedule() {
    int total_time = 0;
    for (int i = 0; i < process_count; i++) {
        total_time += processes[i].execution_time;
        processes[i].waiting_time = total_time - processes[i].execution_time;
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].execution_time;
        // Optimizing based on priority: higher priority gets more execution time
        if (processes[i].priority < 3) { // If high priority
            processes[i].execution_time += 20; // Add more time
        }
    }
}

void sort_processes() {
    for (int i = 0; i < process_count - 1; i++) {
        for (int j = 0; j < process_count - i - 1; j++) {
            if (processes[j].priority > processes[j + 1].priority) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void simulate_boot_optimization() {
    printf("Starting the boot process optimization...\n");
    initialize_processes();
    printf("\nInitial Process List:\n");
    display_processes();

    printf("\nSorting Processes by Priority...\n");
    sort_processes();
    optimize_schedule();

    printf("\nOptimized Process List:\n");
    display_processes();
}

int main(void) {
    simulate_boot_optimization();
    return 0;
}