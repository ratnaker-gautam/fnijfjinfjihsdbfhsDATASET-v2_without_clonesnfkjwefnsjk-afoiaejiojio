//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50
#define MAX_PROCESS_COMMAND 100

typedef struct {
    char name[MAX_PROCESS_NAME];
    char command[MAX_PROCESS_COMMAND];
    int priority;
    int state;
} Process;

int numProcesses = 0;
Process processes[MAX_PROCESSES];

void addProcess(char* name, char* command, int priority) {
    if (numProcesses >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }
    strncpy(processes[numProcesses].name, name, MAX_PROCESS_NAME);
    strncpy(processes[numProcesses].command, command, MAX_PROCESS_COMMAND);
    processes[numProcesses].priority = priority;
    processes[numProcesses].state = 0;
    numProcesses++;
}

void removeProcess(int index) {
    if (index >= numProcesses) {
        printf("Error: Invalid process index.\n");
        return;
    }
    numProcesses--;
    for (int i = index; i < numProcesses; i++) {
        processes[i] = processes[i+1];
    }
}

void printProcesses() {
    printf("Processes:\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("%d. %s (%s)\n", i+1, processes[i].name, processes[i].command);
    }
}

int main() {
    addProcess("Process 1", "command1.exe", 5);
    addProcess("Process 2", "command2.exe", 3);
    addProcess("Process 3", "command3.exe", 7);

    printProcesses();

    removeProcess(1);

    printProcesses();

    return 0;
}