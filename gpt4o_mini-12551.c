//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_PROCESSES 128
#define MAX_STRING_LEN 64

typedef struct {
    char name[MAX_STRING_LEN];
    int priority;
    int isActive;
} Process;

void initializeProcess(Process *proc, const char *name, int priority) {
    strncpy(proc->name, name, MAX_STRING_LEN);
    proc->priority = priority;
    proc->isActive = 1; // Process is active by default
}

void listProcesses(Process processes[], int count) {
    printf("Active Processes:\n");
    for (int i = 0; i < count; i++) {
        if (processes[i].isActive) {
            printf(" - %s (Priority: %d)\n", processes[i].name, processes[i].priority);
        }
    }
}

void optimizeProcesses(Process processes[], int *count) {
    // Sort processes by priority in descending order
    for (int i = 0; i < *count - 1; i++) {
        for (int j = 0; j < *count - i - 1; j++) {
            if (processes[j].priority < processes[j + 1].priority) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void deactivateProcess(Process *proc) {
    proc->isActive = 0; // Mark process as inactive
    printf("Process %s is now inactive.\n", proc->name);
}

void simulateStartup(Process processes[], int *count) {
    printf("Starting up the system...\n");
    sleep(1);
    
    for (int i = 0; i < *count; i++) {
        printf("Initializing process: %s...\n", processes[i].name);
        sleep(1);
    }
    
    printf("System startup complete.\n");
}

void systemCheckpoint() {
    printf("Creating system checkpoint...\n");
    sleep(1);
    printf("Checkpoint created successfully.\n");
}

void reportStatus(Process processes[], int count) {
    printf("System Status Report:\n");
    printf("----------------------\n");
    listProcesses(processes, count);
}

int main() {
    Process processes[MAX_PROCESSES];
    int processCount = 0;

    // Initialize some default processes
    initializeProcess(&processes[processCount++], "Kernel", 5);
    initializeProcess(&processes[processCount++], "User Interface", 4);
    initializeProcess(&processes[processCount++], "Network Manager", 3);
    initializeProcess(&processes[processCount++], "File System", 2);
    initializeProcess(&processes[processCount++], "Logging Service", 1);
    
    // Simulate the startup process
    simulateStartup(processes, &processCount);
    
    // Report initial status
    reportStatus(processes, processCount);
    
    // Create a checkpoint after startup
    systemCheckpoint();
    
    // Optimize processes based on priority
    optimizeProcesses(processes, &processCount);
    printf("Processes optimized based on priority.\n");
    
    // Report status after optimization
    reportStatus(processes, processCount);
    
    // Deactivate a process for demonstration
    deactivateProcess(&processes[3]); // Deactivating "File System"
    
    // Final status report
    reportStatus(processes, processCount);
    
    return 0;
}