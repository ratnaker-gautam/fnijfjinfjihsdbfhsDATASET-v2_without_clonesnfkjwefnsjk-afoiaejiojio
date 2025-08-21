//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int ram_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char *name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached\n");
        return;
    }

    Process *process = &processes[num_processes];
    strncpy(process->name, name, MAX_PROCESS_NAME);
    process->pid = pid;
    process->ram_usage = 0;

    num_processes++;
}

void update_process_ram_usage(int pid, int ram_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID: %d, RAM Usage: %d KB)\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("Chrome", 1234);
    add_process("Firefox", 5678);

    while (1) {
        print_processes();
        sleep(5);
    }

    return 0;
}