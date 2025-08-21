//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct process_info {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int memory_usage;
} ProcessInfo;

int num_processes = 0;
ProcessInfo processes[MAX_PROCESSES];

void read_processes() {
    FILE *fp;
    char line[1024];
    char *name;
    int pid;
    int memory_usage;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            name = strtok(line, " ");
        } else if (strncmp(line, "Pid:", 4) == 0) {
            pid = atoi(strtok(line, " "));
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            memory_usage = atoi(strtok(line, " "));
        }
    }

    fclose(fp);

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = pid;
    processes[num_processes].memory_usage = memory_usage;

    num_processes++;
}

int compare_processes(const void *a, const void *b) {
    return strcmp(((const ProcessInfo *)a)->name, ((const ProcessInfo *)b)->name);
}

void print_processes() {
    qsort(processes, num_processes, sizeof(ProcessInfo), compare_processes);

    printf("Process Name\tPID\tMemory Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-50s\t%-10d\t%-10d\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }
}

int main() {
    read_processes();
    print_processes();

    return 0;
}