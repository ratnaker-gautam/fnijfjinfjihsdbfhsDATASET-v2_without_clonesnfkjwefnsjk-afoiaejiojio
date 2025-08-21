//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME 16

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int ram_usage;
    time_t start_time;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char* name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = 0;
    processes[num_processes].start_time = time(NULL);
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
    printf("PID\tName\tRAM Usage (MB)\tStart Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%s", processes[i].pid, processes[i].name, processes[i].ram_usage / (1024 * 1024), ctime(&processes[i].start_time));
    }
}

int main() {
    char command[100];
    while (1) {
        printf("> ");
        fgets(command, 100, stdin);
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "add") == 0) {
            char name[MAX_PROCESS_NAME];
            int pid;
            sscanf(command, "add %s %d", name, &pid);
            add_process(name, pid);
        } else if (strcmp(command, "update") == 0) {
            int pid, ram_usage;
            sscanf(command, "update %d %d", &pid, &ram_usage);
            update_process_ram_usage(pid, ram_usage);
        } else if (strcmp(command, "print") == 0) {
            print_processes();
        }
    }
    return 0;
}