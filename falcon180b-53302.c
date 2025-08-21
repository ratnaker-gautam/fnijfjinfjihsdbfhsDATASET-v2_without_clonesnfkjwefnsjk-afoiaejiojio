//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int memoryUsage;
} process;

process processes[MAX_PROCESSES];
int numProcesses = 0;

void addProcess(char* name, int pid) {
    if (numProcesses >= MAX_PROCESSES) {
        printf("Error: maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[numProcesses].name, name, MAX_PROCESS_NAME);
    processes[numProcesses].pid = pid;
    processes[numProcesses].memoryUsage = 0;
    numProcesses++;
}

void updateProcessMemoryUsage(int pid, int memoryUsage) {
    for (int i = 0; i < numProcesses; i++) {
        if (processes[i].pid == pid) {
            processes[i].memoryUsage = memoryUsage;
            return;
        }
    }
}

void printProcesses() {
    printf("Processes:\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("%s (PID %d): %d bytes\n", processes[i].name, processes[i].pid, processes[i].memoryUsage);
    }
}

int main() {
    addProcess("Main program", getpid());

    while (1) {
        printProcesses();
        sleep(5);
    }

    return 0;
}