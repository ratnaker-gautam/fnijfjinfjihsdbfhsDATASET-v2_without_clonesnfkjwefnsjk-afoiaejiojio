//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[32];
    int cpu_usage;
    int memory_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    num_processes++;
    processes[num_processes - 1].pid = pid;
    strncpy(processes[num_processes - 1].name, name, 32);
}

void update_process_info() {
    FILE* fp;
    char filename[32];
    int i;

    for (i = 0; i < num_processes; i++) {
        sprintf(filename, "/proc/%d/stat", processes[i].pid);
        fp = fopen(filename, "r");

        if (fp == NULL) {
            printf("Error: Process %d not found.\n", processes[i].pid);
            continue;
        }

        fscanf(fp, "%*d %*s %*c %*d %*d %*d %*d %*d %*d %d %*d", &processes[i].cpu_usage);
        fclose(fp);

        sprintf(filename, "/proc/%d/status", processes[i].pid);
        fp = fopen(filename, "r");

        if (fp == NULL) {
            printf("Error: Process %d not found.\n", processes[i].pid);
            continue;
        }

        fscanf(fp, "Name:\t%31s", processes[i].name);
        fscanf(fp, "VmSize:\t%d kB", &processes[i].memory_usage);
        fclose(fp);
    }
}

void print_process_info() {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-5d %-32s %-10d %d\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].memory_usage);
    }
}

int main() {
    int i;

    for (i = 1; i <= num_processes; i++) {
        add_process(i, "Process");
    }

    while (1) {
        update_process_info();
        print_process_info();
        sleep(1);
    }

    return 0;
}