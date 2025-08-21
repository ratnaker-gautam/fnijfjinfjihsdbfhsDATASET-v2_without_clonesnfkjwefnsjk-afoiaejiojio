//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int memoryUsage;
} Process;

Process processes[MAX_PROCESSES];
int numProcesses = 0;

void init() {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "VmSize") == 0) {
            processes[i].pid = getpid();
            strcpy(processes[i].name, "RAM usage monitor");
            processes[i].memoryUsage = atoi(token + strlen(token) + 1);
            i++;
        }
    }

    fclose(fp);
}

void update() {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "VmSize") == 0) {
            for (int j = 0; j < numProcesses; j++) {
                if (processes[j].pid == getpid()) {
                    processes[j].memoryUsage = atoi(token + strlen(token) + 1);
                    break;
                }
            }
        }
    }

    fclose(fp);
}

void print() {
    printf("PID\tName\tRAM usage (KB)\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memoryUsage);
    }
}

int main() {
    init();
    while (1) {
        update();
        print();
        sleep(1);
    }

    return 0;
}