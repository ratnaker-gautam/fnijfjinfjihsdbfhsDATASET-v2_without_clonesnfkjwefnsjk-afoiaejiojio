//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50
#define MAX_PROCESS_ID_LENGTH 20

typedef struct {
    char processName[MAX_PROCESS_NAME_LENGTH];
    char processID[MAX_PROCESS_ID_LENGTH];
    int processStatus;
} Process;

void getProcesses(Process* processes, int numProcesses) {
    char command[100];
    sprintf(command, "tasklist /v /fi \"STATUS eq running\"");
    FILE* pipe = popen(command, "r");
    if (pipe == NULL) {
        printf("Error: Failed to get running processes.\n");
        exit(1);
    }

    Process* currentProcess = processes;
    char line[1000];
    while (fgets(line, sizeof(line), pipe)!= NULL) {
        if (numProcesses == MAX_PROCESSES) {
            printf("Error: Too many running processes.\n");
            exit(1);
        }

        char* nameStart = strstr(line, "Image Name:");
        if (nameStart == NULL) {
            continue;
        }
        nameStart += strlen("Image Name:");

        char* nameEnd = strchr(nameStart, '\r');
        if (nameEnd == NULL) {
            continue;
        }
        *nameEnd = '\0';
        strncpy(currentProcess->processName, nameStart, MAX_PROCESS_NAME_LENGTH - 1);

        char* idStart = strstr(line, "PID:");
        if (idStart == NULL) {
            continue;
        }
        idStart += strlen("PID:");

        char* idEnd = strchr(idStart, '\r');
        if (idEnd == NULL) {
            continue;
        }
        *idEnd = '\0';
        strncpy(currentProcess->processID, idStart, MAX_PROCESS_ID_LENGTH - 1);

        currentProcess->processStatus = 1;
        currentProcess++;
        numProcesses++;
    }

    pclose(pipe);
}

void printProcesses(Process* processes, int numProcesses) {
    printf("Process Name\tProcess ID\tStatus\n");
    for (int i = 0; i < numProcesses; i++) {
        printf("%s\t%s\t%d\n", processes[i].processName, processes[i].processID, processes[i].processStatus);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int numProcesses = 0;

    getProcesses(processes, numProcesses);
    printProcesses(processes, numProcesses);

    return 0;
}