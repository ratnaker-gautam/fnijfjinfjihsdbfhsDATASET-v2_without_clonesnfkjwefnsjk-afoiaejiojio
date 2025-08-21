//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int priority;
} Process;

Process processQueue[MAX_PROCESSES];
int processCount = 0;

void addProcess(const char *name, int priority) {
    if (processCount < MAX_PROCESSES) {
        strncpy(processQueue[processCount].name, name, MAX_NAME_LENGTH);
        processQueue[processCount].priority = priority;
        processCount++;
    } else {
        printf("Process queue is full. Cannot add more processes.\n");
    }
}

void sortProcesses() {
    for (int i = 0; i < processCount - 1; i++) {
        for (int j = i + 1; j < processCount; j++) {
            if (processQueue[i].priority < processQueue[j].priority) {
                Process temp = processQueue[i];
                processQueue[i] = processQueue[j];
                processQueue[j] = temp;
            }
        }
    }
}

void displayProcesses() {
    printf("Scheduled Processes (by Priority):\n");
    for (int i = 0; i < processCount; i++) {
        printf("Process Name: %s, Priority: %d\n", processQueue[i].name, processQueue[i].priority);
    }
}

void executeProcesses() {
    for (int i = 0; i < processCount; i++) {
        printf("Executing process: %s with priority %d\n", processQueue[i].name, processQueue[i].priority);
        sleep(1); // Simulate process execution with sleep
    }
}

void cleanup() {
    processCount = 0;
    memset(processQueue, 0, sizeof(processQueue));
}

int main() {
    addProcess("Init", 1);
    addProcess("System Check", 2);
    addProcess("Driver Initialization", 3);
    addProcess("File System Mount", 4);
    addProcess("User Environment Setup", 5);
    addProcess("Network Initialization", 6);

    // Sort processes by priority
    sortProcesses();
    displayProcesses();

    // Execute the processes
    executeProcesses();

    // After execution, cleanup the process queue
    cleanup();

    return 0;
}