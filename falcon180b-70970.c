//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LEN 80

struct process {
    int pid;
    int cpu_usage;
    char command[MAX_COMMAND_LEN];
};

void get_processes(struct process *processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_PROCESSES) {
            break;
        }

        if (strncmp(line, "Name:", 5) == 0) {
            token = strtok(line + 6, " ");
            strncpy(processes[i].command, token, MAX_COMMAND_LEN);
        } else if (strncmp(line, "Pid:", 4) == 0) {
            token = strtok(line + 5, " ");
            processes[i].pid = atoi(token);
        } else if (strncmp(line, "CPU usage:", 10) == 0) {
            token = strtok(line + 11, " ");
            processes[i].cpu_usage = atoi(token);
        }

        i++;
    }

    fclose(fp);
}

void print_processes(struct process *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("PID: %d\tCPU Usage: %d%%\tCommand: %s\n", processes[i].pid, processes[i].cpu_usage, processes[i].command);
    }
}

int main(int argc, char *argv[]) {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    get_processes(processes);
    print_processes(processes, num_processes);

    return 0;
}