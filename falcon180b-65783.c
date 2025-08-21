//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50
#define MAX_PROCESS_ID_LENGTH 20

typedef struct {
    int id;
    char name[MAX_PROCESS_NAME_LENGTH];
    int memoryUsage;
} Process;

int main() {
    int numProcesses = 0;
    Process processes[MAX_PROCESSES];
    char input[100];

    // Initialize all processes with 0 memory usage
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = -1;
        strcpy(processes[i].name, "");
        processes[i].memoryUsage = 0;
    }

    // Read input until end of file
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        // Parse input line
        char *token = strtok(input, " ");
        int id = atoi(token);
        token = strtok(NULL, " ");
        strncpy(processes[id].name, token, MAX_PROCESS_NAME_LENGTH);
        processes[id].memoryUsage = atoi(strtok(NULL, " "));

        // Update number of processes if necessary
        if (id >= numProcesses) {
            numProcesses = id + 1;
        }
    }

    // Print header
    printf("Process ID\tProcess Name\tMemory Usage (KB)\n");

    // Print processes
    for (int i = 0; i < numProcesses; i++) {
        if (processes[i].id!= -1) {
            printf("%d\t%s\t%d\n", processes[i].id, processes[i].name, processes[i].memoryUsage);
        }
    }

    return 0;
}