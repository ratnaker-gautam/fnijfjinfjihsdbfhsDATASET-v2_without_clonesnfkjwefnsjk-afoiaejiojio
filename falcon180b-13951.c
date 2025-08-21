//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[64];
    int pid;
    int memory_usage;
} Process;

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int i;

    // Initialize the list of processes
    for (i = 0; i < MAX_PROCESSES; i++) {
        memset(&processes[i], 0, sizeof(Process));
    }

    // Read the list of processes from the system
    FILE *fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/task/\n");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int pid = atoi(line);
        char path[256];
        sprintf(path, "/proc/%d/stat", pid);

        FILE *stat_fp = fopen(path, "r");
        if (stat_fp == NULL) {
            continue;
        }

        char stat_line[256];
        if (fgets(stat_line, sizeof(stat_line), stat_fp) == NULL) {
            fclose(stat_fp);
            continue;
        }

        char *token = strtok(stat_line, " ");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                int memory_usage = atoi(strtok(NULL, " "));
                strcpy(processes[num_processes].name, line);
                processes[num_processes].pid = pid;
                processes[num_processes].memory_usage = memory_usage;
                num_processes++;
                break;
            }
            token = strtok(NULL, " ");
        }

        fclose(stat_fp);
    }

    fclose(fp);

    // Sort the list of processes by memory usage
    for (i = 0; i < num_processes - 1; i++) {
        for (int j = i + 1; j < num_processes; j++) {
            if (processes[i].memory_usage < processes[j].memory_usage) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    // Print the list of processes
    printf("Process\tPID\tMemory Usage (kB)\n");
    for (i = 0; i < num_processes; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }

    return 0;
}