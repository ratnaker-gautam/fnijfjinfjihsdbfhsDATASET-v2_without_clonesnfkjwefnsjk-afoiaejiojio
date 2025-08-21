//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LEN 50

typedef struct {
    char name[MAX_PROCESS_NAME_LEN];
    int pid;
    int ram_usage;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char* name, int pid, int ram_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN - 1);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = ram_usage;

    num_processes++;
}

void remove_process(int pid) {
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

void update_process_ram_usage(int pid, int new_ram_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = new_ram_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID %d) RAM usage: %d bytes\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("main", getpid(), 0);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}