//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int memoryUsage;
} Process;

Process processes[MAX_NUM_PROCESSES];
int numProcesses = 0;

void readProcesses() {
    FILE *fp;
    char line[100];
    char *token;
    int i;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Cannot open /proc/self/status\n");
        exit(1);
    }

    numProcesses = 0;
    while (fgets(line, 100, fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize:") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                continue;
            }

            for (i = 0; i < numProcesses; i++) {
                if (strcmp(processes[i].name, token) == 0) {
                    processes[i].memoryUsage = atoi(token);
                    break;
                }
            }

            if (i == numProcesses) {
                strncpy(processes[numProcesses].name, token, MAX_PROCESS_NAME_LENGTH);
                processes[numProcesses].pid = getpid();
                processes[numProcesses].memoryUsage = atoi(token);
                numProcesses++;
            }
        }
    }

    fclose(fp);
}

void printProcesses() {
    int i;

    for (i = 0; i < numProcesses; i++) {
        printf("%s (PID %d) - %d KB\n", processes[i].name, processes[i].pid, processes[i].memoryUsage);
    }
}

int main() {
    readProcesses();
    printProcesses();

    return 0;
}