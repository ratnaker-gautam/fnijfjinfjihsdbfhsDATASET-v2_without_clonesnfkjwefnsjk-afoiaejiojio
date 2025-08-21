//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int ram_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].ram_usage = 0;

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

void print_process_info(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            printf("Process ID: %d\n", pid);
            printf("Process Name: %s\n", processes[i].name);
            printf("RAM Usage: %d bytes\n", processes[i].ram_usage);
            break;
        }
    }
}

int main() {
    // Example usage
    add_process(1234, "chrome");
    add_process(5678, "firefox");

    update_process_ram_usage(1234, 100000);
    update_process_ram_usage(5678, 200000);

    print_process_info(1234);
    print_process_info(5678);

    return 0;
}