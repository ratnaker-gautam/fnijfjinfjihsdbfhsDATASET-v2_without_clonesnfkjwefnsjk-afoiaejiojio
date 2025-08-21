//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 1000
#define PROCESS_NAME_LENGTH 80

typedef struct {
    char name[PROCESS_NAME_LENGTH];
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

    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    processes[num_processes].memory_usage = memory_usage;

    num_processes++;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;

            for (; i < num_processes; i++) {
                processes[i] = processes[i+1];
            }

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
    int i;

    printf("Processes:\n");
    for (i = 0; i < num_processes; i++) {
        printf("%-80s %d %d KB\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }
}

int main() {
    add_process("Program A", 1234, 100);
    add_process("Program B", 5678, 200);

    print_processes();

    remove_process(1234);

    update_process_memory_usage(5678, 300);

    print_processes();

    return 0;
}