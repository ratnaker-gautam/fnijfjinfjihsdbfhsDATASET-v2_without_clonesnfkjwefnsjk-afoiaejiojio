//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

#define MAX_PROCESSES 10

typedef struct {
    int pid;
    int priority;
    int bootTime; // in milliseconds
} Process;

void printProcesses(Process processes[], int count) {
    printf("\nCurrent Processes:\n");
    printf("| PID | Priority | Boot Time (ms) |\n");
    printf("|-----|----------|----------------|\n");
    for (int i = 0; i < count; i++) {
        printf("| %3d | %8d | %14d |\n", processes[i].pid, processes[i].priority, processes[i].bootTime);
    }
    printf("\n");
}

void optimizeBootSequence(Process processes[], int count) {
    // Optimizing boot time using priority scheduling
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (processes[j].priority < processes[j + 1].priority) {
                // Swap processes if current priority is less than next
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void simulateBoot(Process processes[], int count) {
    printf("Beginning the boot sequence...\n");
    for (int i = 0; i < count; i++) {
        usleep(processes[i].bootTime * 1000); // sleep for bootTime in milliseconds
        printf("Booted process PID: %d (Priority: %d)\n", processes[i].pid, processes[i].priority);
    }
    printf("All processes have been successfully booted!\n");
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Process processes[MAX_PROCESSES];
    int processCount = rand() % MAX_PROCESSES + 1; // Random number of processes

    // Initialize processes with random values
    for (int i = 0; i < processCount; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = rand() % 10 + 1; // Priority between 1 and 10
        processes[i].bootTime = rand() % 1000 + 500; // Boot time between 500ms and 1500ms
    }

    printProcesses(processes, processCount);
    
    optimizeBootSequence(processes, processCount);
    
    printf("Optimized Boot Sequence:\n");
    printProcesses(processes, processCount);
    
    simulateBoot(processes, processCount);
    
    return 0;
}