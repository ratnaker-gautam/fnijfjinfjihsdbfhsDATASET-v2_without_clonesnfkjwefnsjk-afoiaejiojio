//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct process {
    char name[16];
    int pid;
    int ram_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached.\n");
        return;
    }

    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = 0;
    num_processes++;
}

void update_ram_usage() {
    FILE* file = fopen("/proc/self/stat", "r");
    if (file == NULL) {
        printf("Failed to open /proc/self/stat.\n");
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "VmRSS:", 6) == 0) {
            int ram_usage = atoi(line + 6);
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == getpid()) {
                    processes[i].ram_usage = ram_usage;
                    break;
                }
            }
            break;
        }
    }

    fclose(file);
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID: %d, RAM Usage: %d)\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("RAM Monitor", getpid());

    while (1) {
        update_ram_usage();
        print_processes();
        sleep(1);
    }

    return 0;
}