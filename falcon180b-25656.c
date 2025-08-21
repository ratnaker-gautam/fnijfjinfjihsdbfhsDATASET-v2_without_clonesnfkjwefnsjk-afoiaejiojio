//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int memUsage;
} Process;

int main() {
    int numProcesses = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp;
    char line[100];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "VmSize") == 0) {
            numProcesses++;
        }
    }

    rewind(fp);

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "VmSize") == 0) {
            strcpy(processes[numProcesses].name, "Current process");
            processes[numProcesses].pid = getpid();
            processes[numProcesses].memUsage = atoi(token + strlen("VmSize:") + 1);
            numProcesses++;
        }
    }

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == 0) {
            break;
        }
        printf("%-20s %-10d %-10d KB\n", processes[i].name, processes[i].pid, processes[i].memUsage);
    }

    fclose(fp);
    return 0;
}