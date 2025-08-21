//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 256
#define MAX_PROCESS_COMMAND_LEN 1024

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    char command[MAX_PROCESS_COMMAND_LEN];
    int memory_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name, char* command, int memory_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN);
    strncpy(processes[num_processes].command, command, MAX_PROCESS_COMMAND_LEN);
    processes[num_processes].pid = pid;
    processes[num_processes].memory_usage = memory_usage;

    num_processes++;
}

void update_process_memory_usage(int pid, int memory_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory_usage = memory_usage;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tCommand\tMemory Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].command, processes[i].memory_usage);
    }
}

int main() {
    // Initialize process information
    add_process(1, "init", "init", 100);
    add_process(2, "systemd", "systemd", 250);
    add_process(3, "login", "login", 50);
    add_process(4, "bash", "bash", 100);

    // Simulate process memory usage changes
    update_process_memory_usage(1, 150);
    update_process_memory_usage(2, 400);
    update_process_memory_usage(3, 75);
    update_process_memory_usage(4, 200);

    // Print process information
    print_processes();

    return 0;
}