//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} Process;

void init_processes(Process* processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        strcpy(processes[i].name, "");
        processes[i].pid = 0;
        processes[i].ram_usage = 0;
    }
}

void update_ram_usage(Process* processes) {
    FILE* fp;
    char filename[100];
    char line[100];
    int pid;
    int ram_usage;

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == 0) {
            continue;
        }

        sprintf(filename, "/proc/%d/status", processes[i].pid);

        fp = fopen(filename, "r");
        if (fp == NULL) {
            continue;
        }

        while (fgets(line, sizeof(line), fp)!= NULL) {
            if (strstr(line, "VmSize:")!= NULL) {
                sscanf(line, "VmSize: %d kB", &ram_usage);
                processes[i].ram_usage = ram_usage;
                break;
            }
        }

        fclose(fp);
    }
}

void print_processes(Process* processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == 0) {
            continue;
        }

        printf("PID: %d\tName: %s\tRAM Usage: %d kB\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    init_processes(processes);

    while (1) {
        update_ram_usage(processes);
        print_processes(processes);
        sleep(5);
    }

    return 0;
}