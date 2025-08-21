//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PROCESSES 5
#define TIME_QUANTUM 2

// Structure to define a process
typedef struct {
    int id;
    int burst_time;
    int remaining_time;
} Process;

Process processes[NUM_PROCESSES];

// Function that simulates a process running
void* run_process(void* arg) {
    Process* process = (Process*)arg;
    
    while (process->remaining_time > 0) {
        if (process->remaining_time > TIME_QUANTUM) {
            printf("Process %d is running for %d time units. Remaining time: %d\n", 
                   process->id, TIME_QUANTUM, process->remaining_time);
            process->remaining_time -= TIME_QUANTUM;
            sleep(TIME_QUANTUM); // Simulating the CPU time taken for the time quantum
        } else {
            printf("Process %d is running for %d time units. Remaining time: %d\n", 
                   process->id, process->remaining_time, process->remaining_time);
            sleep(process->remaining_time); // Simulating the time taken for remaining time
            process->remaining_time = 0; // Process has finished
        }
    }

    printf("Process %d has completed its execution.\n", process->id);
    return NULL;
}

// Function to initialize and start processes
void start_processes() {
    pthread_t threads[NUM_PROCESSES];
    
    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].burst_time = rand() % 10 + 1; // Random burst time between 1 and 10
        processes[i].remaining_time = processes[i].burst_time;
        printf("Process %d created with burst time: %d\n", processes[i].id, processes[i].burst_time);
    }

    // Starting threads for all processes
    for (int i = 0; i < NUM_PROCESSES; i++) {
        pthread_create(&threads[i], NULL, run_process, (void*)&processes[i]);
    }

    // Joining threads to ensure all processes complete execution
    for (int i = 0; i < NUM_PROCESSES; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("Starting Round Robin CPU Scheduling Simulation\n");
    start_processes();
    printf("All processes have completed execution.\n");
    return 0;
}