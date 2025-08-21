//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_PROCESSES 5
#define MAX_LOAD 100

typedef struct {
    int id;
    int load;
} Process;

void initialize_processes(Process processes[]) {
    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].load = rand() % MAX_LOAD;
    }
}

void display_processes(Process processes[]) {
    printf("Processes Load:\n");
    printf("----------------------------\n");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("Process ID: %d\tLoad: %d%%\n", processes[i].id, processes[i].load);
    }
    printf("----------------------------\n");
}

int calculate_average_load(Process processes[]) {
    int total_load = 0;
    for (int i = 0; i < NUM_PROCESSES; i++) {
        total_load += processes[i].load;
    }
    return total_load / NUM_PROCESSES;
}

void optimize_processes(Process processes[], int average_load) {
    printf("Optimizing Processes...\n");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        if (processes[i].load > average_load) {
            printf("Reducing load for Process ID: %d from %d%% to %d%%\n", processes[i].id, processes[i].load, average_load);
            processes[i].load = average_load;  // Simulate optimizing by reducing load
        }
    }
    printf("Optimization Completed!\n");
}

void simulate_boot_step_by_step() {
    printf("Booting up system...\n");
    for (int i = 1; i <= 5; i++) {
        sleep(1);
        printf("Boot step %d completed.\n", i);
    }
    printf("System Boot Complete!\n");
}

int main() {
    srand(time(0)); // Seed random number generator
    Process processes[NUM_PROCESSES];

    simulate_boot_step_by_step();
    
    initialize_processes(processes);
    display_processes(processes);
    
    int average_load = calculate_average_load(processes);
    printf("Average Load: %d%%\n", average_load);
    
    optimize_processes(processes, average_load);
    display_processes(processes);
    
    printf("System is ready to handle tasks efficiently!\n");
    return 0;
}