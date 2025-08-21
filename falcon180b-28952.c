//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char *name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Warning: Maximum number of processes reached\n");
        return;
    }
    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = 0;
    num_processes++;
}

void update_ram_usage(int pid, int ram_usage) {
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
        printf("%s (PID %d) - %d bytes\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("kernel", 1);
    add_process("init", 2);
    add_process("systemd", 3);
    add_process("login", 4);
    add_process("bash", 5);

    while (1) {
        print_processes();
        sleep(5);
    }

    return 0;
}