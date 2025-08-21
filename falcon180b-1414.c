//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_PROCESS_ID_LENGTH 20
#define MAX_PROCESS_RAM_USAGE_LENGTH 10

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    char id[MAX_PROCESS_ID_LENGTH];
    int ramUsage;
} Process;

int numProcesses = 0;
Process processes[MAX_PROCESSES];

void addProcess(char* name, char* id, int ramUsage) {
    if (numProcesses >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[numProcesses].name, name, MAX_PROCESS_NAME_LENGTH);
    strncpy(processes[numProcesses].id, id, MAX_PROCESS_ID_LENGTH);
    processes[numProcesses].ramUsage = ramUsage;

    numProcesses++;
}

void removeProcess(char* name) {
    int i;

    for (i = 0; i < numProcesses; i++) {
        if (strcmp(processes[i].name, name) == 0) {
            memmove(&processes[i], &processes[i+1], (numProcesses - i - 1) * sizeof(Process));
            numProcesses--;
            break;
        }
    }
}

void updateProcessRAMUsage(char* name, int ramUsage) {
    int i;

    for (i = 0; i < numProcesses; i++) {
        if (strcmp(processes[i].name, name) == 0) {
            processes[i].ramUsage = ramUsage;
            break;
        }
    }
}

void printProcesses() {
    int i;

    printf("Processes:\n");
    for (i = 0; i < numProcesses; i++) {
        printf("%s (%s) - %d MB\n", processes[i].name, processes[i].id, processes[i].ramUsage);
    }
}

int main() {
    addProcess("Chrome", "1234", 100);
    addProcess("Firefox", "5678", 50);
    addProcess("Notepad", "9101", 10);

    printProcesses();

    removeProcess("Firefox");

    updateProcessRAMUsage("Chrome", 150);

    printProcesses();

    return 0;
}