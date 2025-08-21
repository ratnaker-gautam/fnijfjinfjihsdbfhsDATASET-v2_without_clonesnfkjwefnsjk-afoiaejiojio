//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    unsigned long long memory_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, const char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME_LENGTH);
    process->memory_usage = 0;

    num_processes++;
}

void update_process_memory_usage(int pid, unsigned long long memory_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory_usage = memory_usage;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tMemory Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%llu bytes\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    add_process(getpid(), "Main Program");

    while (1) {
        print_processes();
        sleep(5);
    }

    return 0;
}