//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 256

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    int priority;
    int execution_time;
} Process;

typedef struct {
    Process processes[MAX_PROCESSES];
    int count;
} ProcessList;

void addProcess(ProcessList *plist, const char *name, int priority, int execution_time) {
    if (plist->count < MAX_PROCESSES) {
        strcpy(plist->processes[plist->count].name, name);
        plist->processes[plist->count].priority = priority;
        plist->processes[plist->count].execution_time = execution_time;
        plist->count++;
    } else {
        printf("Maximum process limit reached.\n");
    }
}

void displayProcesses(const ProcessList *plist) {
    printf("\nProcess List:\n");
    for (int i = 0; i < plist->count; i++) {
        printf("Name: %s, Priority: %d, Execution Time: %d\n",
               plist->processes[i].name,
               plist->processes[i].priority,
               plist->processes[i].execution_time);
    }
}

void optimizeProcesses(ProcessList *plist) {
    for (int i = 0; i < plist->count - 1; i++) {
        for (int j = 0; j < plist->count - i - 1; j++) {
            if (plist->processes[j].priority > plist->processes[j + 1].priority) {
                Process temp = plist->processes[j];
                plist->processes[j] = plist->processes[j + 1];
                plist->processes[j + 1] = temp;
            }
        }
    }
}

void executeProcesses(const ProcessList *plist) {
    printf("\nExecuting Processes:\n");
    for (int i = 0; i < plist->count; i++) {
        printf("Executing '%s' for %d seconds...\n", plist->processes[i].name, plist->processes[i].execution_time);
        sleep(plist->processes[i].execution_time);
    }
}

void shapeShiftingOptimization(ProcessList *plist) {
    printf("\nApplying Shape Shifting Optimization...\n");
    
    for (int i = 0; i < plist->count; i++) {
        if (plist->processes[i].execution_time > 5) {
            printf("Transforming '%s' into Lower Execution Process...\n", plist->processes[i].name);
            plist->processes[i].execution_time -= 5; // Simulating a transformation
        }
    }
}

int main() {
    ProcessList plist = { .count = 0 };
    
    addProcess(&plist, "System Update", 1, 10);
    addProcess(&plist, "Disk Cleanup", 3, 14);
    addProcess(&plist, "Memory Optimization", 2, 8);
    addProcess(&plist, "Log Rotation", 4, 5);

    displayProcesses(&plist);

    optimizeProcesses(&plist);
    printf("\nProcesses optimized by priority:\n");
    displayProcesses(&plist);

    shapeShiftingOptimization(&plist);
    printf("\nProcesses after Shape Shifting Optimization:\n");
    displayProcesses(&plist);

    executeProcesses(&plist);

    return 0;
}