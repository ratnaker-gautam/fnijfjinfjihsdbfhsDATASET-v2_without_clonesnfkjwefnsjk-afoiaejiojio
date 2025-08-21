//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LEN 100

typedef struct process {
    char name[MAX_PROCESS_NAME_LEN];
    int pid;
    int memory_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char* name, int pid, int memory_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN);
    processes[num_processes].pid = pid;
    processes[num_processes].memory_usage = memory_usage;

    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            break;
        }
    }
}

void update_process_memory_usage(int pid, int memory_usage) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory_usage = memory_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    printf("ID\tName\tMemory Usage\n");
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    add_process("main", 1, 1024);
    add_process("child1", 2, 2048);
    add_process("child2", 3, 4096);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}