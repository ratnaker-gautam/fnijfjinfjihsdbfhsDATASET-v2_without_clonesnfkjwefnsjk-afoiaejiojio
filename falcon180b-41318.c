//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct process {
    char name[20];
    int pid;
    int memoryUsage;
} Process;

int main() {
    int numProcesses = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp;
    char line[100];
    char *token;

    printf("Starting RAM usage monitor...\n");

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                processes[numProcesses].memoryUsage = atoi(strtok(NULL, " "));
                strcpy(processes[numProcesses].name, "self");
                processes[numProcesses].pid = getpid();
                numProcesses++;
                break;
            }
            token = strtok(NULL, ":");
        }
    }

    fclose(fp);

    while (1) {
        printf("\nRAM usage by process:\n");
        for (int i = 0; i < numProcesses; i++) {
            printf("%s (%d) - %d KB\n", processes[i].name, processes[i].pid, processes[i].memoryUsage / 1024);
        }

        printf("\nPress any key to refresh...\n");
        getchar();

        fp = fopen("/proc/self/status", "r");
        if (fp == NULL) {
            printf("Error opening file\n");
            exit(1);
        }

        numProcesses = 0;
        while (fgets(line, sizeof(line), fp)!= NULL) {
            token = strtok(line, ":");
            while (token!= NULL) {
                if (strcmp(token, "VmSize") == 0) {
                    processes[numProcesses].memoryUsage = atoi(strtok(NULL, " "));
                    strcpy(processes[numProcesses].name, "self");
                    processes[numProcesses].pid = getpid();
                    numProcesses++;
                    break;
                }
                token = strtok(NULL, ":");
            }
        }

        fclose(fp);
    }

    return 0;
}