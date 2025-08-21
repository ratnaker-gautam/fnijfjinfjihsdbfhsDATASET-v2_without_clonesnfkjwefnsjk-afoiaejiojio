//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int memoryUsage;
} Process;

Process processes[MAX_PROCESSES];
int numProcesses = 0;

void addProcess(char* name, int pid) {
    strncpy(processes[numProcesses].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[numProcesses].pid = pid;
    processes[numProcesses].memoryUsage = 0;
    numProcesses++;
}

int findProcessByPid(int pid) {
    for (int i = 0; i < numProcesses; i++) {
        if (processes[i].pid == pid) {
            return i;
        }
    }
    return -1;
}

int getProcessMemoryUsage(int pid) {
    char filename[100];
    sprintf(filename, "/proc/%d/status", pid);
    FILE* file = fopen(filename, "r");
    char line[100];
    while (fgets(line, 100, file)) {
        if (strncmp(line, "VmSize:", 7) == 0) {
            int value = atoi(line + 7);
            return value;
        }
    }
    fclose(file);
    return -1;
}

void updateProcessMemoryUsage(int pid) {
    int index = findProcessByPid(pid);
    if (index!= -1) {
        processes[index].memoryUsage = getProcessMemoryUsage(pid);
    }
}

void printProcesses() {
    printf("Process\tPID\tMemory Usage\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].memoryUsage);
    }
}

int main() {
    addProcess("init", 1);
    while (1) {
        for (int i = 0; i < numProcesses; i++) {
            updateProcessMemoryUsage(processes[i].pid);
        }
        printProcesses();
        sleep(1);
    }
    return 0;
}