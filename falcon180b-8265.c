//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int cpuUsage;
} Process;

int numProcesses = 0;
Process processes[MAX_PROCESSES];

void addProcess(int pid, char* name) {
    if (numProcesses >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached\n");
        return;
    }

    Process* newProcess = &processes[numProcesses];
    newProcess->pid = pid;
    strncpy(newProcess->name, name, MAX_PROCESS_NAME);
    newProcess->cpuUsage = 0;

    numProcesses++;
}

void updateProcessCPUUsage(int pid, int cpuUsage) {
    for (int i = 0; i < numProcesses; i++) {
        if (processes[i].pid == pid) {
            processes[i].cpuUsage = cpuUsage;
            break;
        }
    }
}

void printProcesses() {
    printf("PID\tName\tCPU Usage\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].cpuUsage);
    }
}

int main() {
    addProcess(1, "init");

    while (1) {
        printProcesses();
        sleep(5);
    }

    return 0;
}