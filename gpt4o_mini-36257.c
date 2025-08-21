//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>

#define MAX_PROCESSES 10
#define MAX_FILES 20
#define BUFFER_SIZE 256

typedef struct {
    char name[BUFFER_SIZE];
    int priority; // Lower number means higher priority
    int loadTime; // Time taken to load in seconds
} Process;

typedef struct {
    char fileName[BUFFER_SIZE];
    double size; // Size in MB
} DiskFile;

Process processList[MAX_PROCESSES];
DiskFile diskFiles[MAX_FILES];

void initializeProcesses() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        snprintf(processList[i].name, BUFFER_SIZE, "Process_%d", i + 1);
        processList[i].priority = rand() % 5 + 1;  // Priority from 1 to 5
        processList[i].loadTime = rand() % 3 + 1; // Load time from 1 to 3 seconds
    }
}

void initializeDiskFiles() {
    for (int i = 0; i < MAX_FILES; i++) {
        snprintf(diskFiles[i].fileName, BUFFER_SIZE, "File_%d.bin", i + 1);
        diskFiles[i].size = (rand() % 1000 + 1) / 10.0; // Size from 0.1MB to 100MB
    }
}

int compareProcesses(const void *a, const void *b) {
    return ((Process *)a)->priority - ((Process *)b)->priority;
}

void *loadProcess(void *arg) {
    Process *proc = (Process *)arg;
    printf("Loading %s with priority %d...\n", proc->name, proc->priority);
    sleep(proc->loadTime);
    printf("Finished loading %s in %d seconds.\n", proc->name, proc->loadTime);
    return NULL;
}

void optimizeBootSequence() {
    qsort(processList, MAX_PROCESSES, sizeof(Process), compareProcesses);
    
    pthread_t threads[MAX_PROCESSES];
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        pthread_create(&threads[i], NULL, loadProcess, (void *)&processList[i]);
    }
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        pthread_join(threads[i], NULL);
    }
}

void displayLoadedFiles() {
    printf("Loaded Disk Files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        printf(" - %s (%.1f MB)\n", diskFiles[i].fileName, diskFiles[i].size);
    }
}

void cleanupResources() {
    // Simulate resource cleanup
    printf("Cleaning up resources...\n");
    sleep(1);
    printf("Cleanup complete.\n");
}

int main() {
    srand(time(NULL)); // Seed for randomness

    printf("Boot Optimizer Program Starting...\n");
    initializeProcesses();
    initializeDiskFiles();

    printf("Optimizing boot sequence...\n");
    optimizeBootSequence();

    displayLoadedFiles();

    cleanupResources();

    printf("Boot Optimizer Program Completed.\n");
    return 0;
}