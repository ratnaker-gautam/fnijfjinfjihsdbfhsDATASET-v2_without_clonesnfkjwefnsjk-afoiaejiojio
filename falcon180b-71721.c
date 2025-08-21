//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    int memory_usage;
} Process;

int get_processes(Process *processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_PROCESSES) {
            break;
        }

        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                continue;
            }

            processes[count].pid = getpid();
            strncpy(processes[count].name, "Current process", 16);
            processes[count].memory_usage = atoi(token) / 1024; // Convert to KB
            count++;
        }
    }

    fclose(fp);
    return count;
}

void print_processes(Process *processes, int count) {
    printf("Process\tPID\tMemory Usage (KB)\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count = get_processes(processes);

    if (count <= 0) {
        printf("Error: Failed to get process list.\n");
        return 1;
    }

    print_processes(processes, count);

    return 0;
}