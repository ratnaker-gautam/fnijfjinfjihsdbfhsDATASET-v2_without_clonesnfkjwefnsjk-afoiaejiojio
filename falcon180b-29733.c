//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

struct process {
    char name[20];
    int pid;
    int memory_usage;
};

void get_processes(struct process processes[], int *num_processes) {
    FILE *fp;
    char line[100];
    char *token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            token = strtok(line, ":");
            strcpy(processes[count].name, token);
        } else if (strncmp(line, "Pid:", 4) == 0) {
            token = strtok(line, ":");
            processes[count].pid = atoi(token);
        } else if (strncmp(line, "VmSize:", 7) == 0) {
            token = strtok(line, ":");
            processes[count].memory_usage = atoi(token) * (getpagesize() / 1024);
        }

        count++;
    }

    fclose(fp);

    *num_processes = count;
}

void print_processes(struct process processes[], int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%s (PID %d) is using %d KB of memory.\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes;

    get_processes(processes, &num_processes);
    print_processes(processes, num_processes);

    return 0;
}