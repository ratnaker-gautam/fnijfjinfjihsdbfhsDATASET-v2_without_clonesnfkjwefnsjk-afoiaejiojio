//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PROCESSES 100

struct process {
    char name[20];
    int pid;
    int memory;
};

int main() {
    int num_processes = 0;
    int total_memory = 0;
    struct process processes[MAX_PROCESSES];

    // Initialize all processes to NULL
    for(int i=0; i<MAX_PROCESSES; i++) {
        processes[i].pid = -1;
    }

    // Read in the number of processes
    printf("Enter the number of processes: ");
    scanf("%d", &num_processes);

    // Read in the processes
    printf("Enter the processes:\n");
    for(int i=0; i<num_processes; i++) {
        printf("Process %d: ", i+1);
        scanf("%s", processes[i].name);
        printf("PID: ");
        scanf("%d", &processes[i].pid);
        printf("Memory usage: ");
        scanf("%d", &processes[i].memory);
        total_memory += processes[i].memory;
    }

    // Print out the summary
    printf("\nSummary:\n");
    printf("Total number of processes: %d\n", num_processes);
    printf("Total memory usage: %d bytes\n", total_memory);

    // Print out the processes
    printf("\nProcesses:\n");
    for(int i=0; i<num_processes; i++) {
        printf("%s (%d): %d bytes\n", processes[i].name, processes[i].pid, processes[i].memory);
    }

    return 0;
}