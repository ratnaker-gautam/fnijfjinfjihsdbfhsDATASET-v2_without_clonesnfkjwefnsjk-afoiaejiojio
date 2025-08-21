//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    unsigned int pid;
    unsigned int ram_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char* name, unsigned int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process new_process;
    strcpy(new_process.name, name);
    new_process.pid = pid;
    new_process.ram_usage = 0;

    processes[num_processes] = new_process;
    num_processes++;
}

void remove_process(unsigned int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;

            for (int j = i; j < num_processes; j++) {
                processes[j] = processes[j + 1];
            }

            break;
        }
    }
}

void update_ram_usage(unsigned int pid, unsigned int ram_usage) {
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
        printf("%s (PID: %d, RAM usage: %d bytes)\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("Example process", 1234);
    add_process("Another process", 5678);

    update_ram_usage(1234, 100000);
    update_ram_usage(5678, 200000);

    print_processes();

    remove_process(1234);

    print_processes();

    return 0;
}