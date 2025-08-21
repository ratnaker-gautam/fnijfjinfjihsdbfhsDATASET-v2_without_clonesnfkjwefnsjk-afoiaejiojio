//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100 // Maximum number of processes that can be optimized
#define MAX_PROCESS_NAME 50 // Maximum length of a process name

typedef struct {
    char name[MAX_PROCESS_NAME]; // Process name
    int id; // Process ID
    int priority; // Process priority
} Process;

int num_processes = 0; // Number of processes currently being optimized
Process processes[MAX_PROCESSES]; // Array of processes being optimized

void add_process(char* name, int id, int priority) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        exit(1);
    }
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME);
    processes[num_processes].id = id;
    processes[num_processes].priority = priority;
    num_processes++;
}

void sort_processes() {
    for (int i = 0; i < num_processes - 1; i++) {
        for (int j = i + 1; j < num_processes; j++) {
            if (processes[i].priority < processes[j].priority) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

int main() {
    add_process("Process 1", 1, 5);
    add_process("Process 2", 2, 3);
    add_process("Process 3", 3, 7);
    add_process("Process 4", 4, 1);
    add_process("Process 5", 5, 6);

    printf("Unsorted processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (%d)\n", processes[i].id, processes[i].name, processes[i].priority);
    }

    sort_processes();

    printf("\nSorted processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (%d)\n", processes[i].id, processes[i].name, processes[i].priority);
    }

    return 0;
}