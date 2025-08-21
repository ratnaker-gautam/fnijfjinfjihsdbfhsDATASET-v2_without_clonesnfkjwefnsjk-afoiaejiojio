//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PROCESSES 1000

typedef struct Process {
    int pid;
    char name[20];
    int memoryUsage;
    bool isRunning;
} Process;

int numProcesses = 0;
Process processes[MAX_PROCESSES];

void addProcess(int pid, char* name, int memoryUsage) {
    if (numProcesses >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[numProcesses].pid = pid;
    strcpy(processes[numProcesses].name, name);
    processes[numProcesses].memoryUsage = memoryUsage;
    processes[numProcesses].isRunning = true;

    numProcesses++;
}

void removeProcess(int pid) {
    int i;

    for (i = 0; i < numProcesses; i++) {
        if (processes[i].pid == pid) {
            processes[i].isRunning = false;
            printf("Process %d (%s) removed.\n", pid, processes[i].name);
            break;
        }
    }
}

void updateProcessMemoryUsage(int pid, int newMemoryUsage) {
    int i;

    for (i = 0; i < numProcesses; i++) {
        if (processes[i].pid == pid) {
            processes[i].memoryUsage = newMemoryUsage;
            printf("Process %d (%s) memory usage updated to %d bytes.\n", pid, processes[i].name, newMemoryUsage);
            break;
        }
    }
}

void printProcesses() {
    int i;

    for (i = 0; i < numProcesses; i++) {
        if (processes[i].isRunning) {
            printf("%d (%s) - %d bytes\n", processes[i].pid, processes[i].name, processes[i].memoryUsage);
        }
    }
}

int main() {
    addProcess(1234, "Chrome", 500000);
    addProcess(5678, "Firefox", 300000);
    addProcess(9012, "VS Code", 200000);

    printProcesses();

    removeProcess(5678);

    printProcesses();

    updateProcessMemoryUsage(1234, 600000);

    printProcesses();

    return 0;
}