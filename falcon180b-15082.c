//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 20
#define MAX_PROCESS_PRIORITY 10
#define MAX_PROCESS_MEMORY_SIZE 100
#define MAX_PROCESS_CPU_TIME 100

typedef struct process {
    char name[MAX_PROCESS_NAME_LEN];
    int priority;
    int memory_size;
    int cpu_time;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int priority, int memory_size, int cpu_time) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN);
    processes[num_processes].priority = priority;
    processes[num_processes].memory_size = memory_size;
    processes[num_processes].cpu_time = cpu_time;

    num_processes++;
}

void remove_process(int index) {
    if (index < 0 || index >= num_processes) {
        printf("Error: Invalid process index.\n");
        return;
    }

    num_processes--;

    for (int i = index; i < num_processes; i++) {
        strcpy(processes[i].name, processes[i+1].name);
        processes[i].priority = processes[i+1].priority;
        processes[i].memory_size = processes[i+1].memory_size;
        processes[i].cpu_time = processes[i+1].cpu_time;
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d)\n", processes[i].name, processes[i].priority);
    }
}

int main() {
    add_process("Process 1", 5, 50, 10);
    add_process("Process 2", 3, 20, 5);
    add_process("Process 3", 8, 80, 15);

    print_processes();

    remove_process(1);

    print_processes();

    return 0;
}