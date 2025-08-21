//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000

typedef struct process {
    char name[16];
    int pid;
    int ram_usage;
} Process;

int get_process_info(Process *processes, int num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= num_processes) {
            break;
        }

        token = strtok(line, ": ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Name:") == 0) {
            strcpy(processes[i].name, strtok(NULL, ": "));
        } else if (strcmp(token, "Pid:") == 0) {
            processes[i].pid = atoi(strtok(NULL, ": "));
        } else if (strcmp(token, "VmSize:") == 0) {
            processes[i].ram_usage = atoi(strtok(NULL, ": ")) / 1024; // Convert to KB
        }

        i++;
    }

    fclose(fp);

    return 0;
}

void print_process_info(Process *processes, int num_processes) {
    printf("Process Name\tPID\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-16s\t%d\t\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    get_process_info(processes, MAX_PROCESSES);
    num_processes = MAX_PROCESSES;

    print_process_info(processes, num_processes);

    return 0;
}