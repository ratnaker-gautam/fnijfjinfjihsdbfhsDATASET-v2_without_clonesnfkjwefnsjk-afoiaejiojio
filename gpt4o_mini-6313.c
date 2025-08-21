//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define TIME_QUANTUM 3

typedef struct Process {
    int id;
    int burst_time;
    int remaining_time;
    bool is_completed;
} Process;

Process process_list[MAX_PROCESSES];
int process_count = 0;

void add_process(int burst_time) {
    if (process_count >= MAX_PROCESSES) {
        fprintf(stderr, "Warning! Attempt to exceed maximum process count.\n");
        exit(EXIT_FAILURE); // Exiting for safety!
    }
    
    process_list[process_count].id = process_count + 1; // Process ID starts at 1
    process_list[process_count].burst_time = burst_time;
    process_list[process_count].remaining_time = burst_time;
    process_list[process_count].is_completed = false;
    process_count++;
}

void display_processes() {
    printf("Current Processes in the System:\n");
    printf("ID\tBurst Time\tRemaining Time\tCompleted\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%d\t%d\t\t%d\t\t%s\n", 
               process_list[i].id, 
               process_list[i].burst_time, 
               process_list[i].remaining_time, 
               (process_list[i].is_completed ? "Yes" : "No"));
    }
    
    printf("\n");
}

void round_robin_schedule() {
    int completed_count = 0;
    int time = 0;

    while (completed_count < process_count) {
        for (int i = 0; i < process_count; i++) {
            if (process_list[i].remaining_time > 0) {
                printf("Time %d: Process %d is executing...\n", time, process_list[i].id);
                
                if (process_list[i].remaining_time > TIME_QUANTUM) {
                    sleep(TIME_QUANTUM); // Simulate time passing
                    process_list[i].remaining_time -= TIME_QUANTUM;
                    time += TIME_QUANTUM;
                } else {
                    sleep(process_list[i].remaining_time); // Simulate time passing
                    time += process_list[i].remaining_time;
                    process_list[i].remaining_time = 0;
                    process_list[i].is_completed = true; // Mark as completed
                    completed_count++;
                    printf("Time %d: Process %d completed!\n", time, process_list[i].id);
                }
            }
        }
    }
}

int main() {
    printf("Welcome to the Paranoid CPU Scheduler!\n");
    printf("I always double-check my processes...\n\n");

    // Adding processes
    add_process(10);
    add_process(5);
    add_process(8);
    add_process(12);
    add_process(20);
    
    // Display processes for confirmation
    display_processes();

    // Start the scheduling process
    printf("Commencing the paranoid Round Robin scheduling...\n");
    round_robin_schedule();

    printf("All processes have been executed. System is secure...\n");
    return 0;
}