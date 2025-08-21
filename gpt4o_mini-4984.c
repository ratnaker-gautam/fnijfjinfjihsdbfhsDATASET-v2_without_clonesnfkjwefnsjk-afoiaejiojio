//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 10
#define BUFFER_SIZE 256

struct Process {
    int pid;
    int priority;
    int bootTime;
    char name[50];
};

void initializeProcesses(struct Process processes[]);
void sortProcesses(struct Process processes[], int n);
void displayProcesses(struct Process processes[], int n);
void bootProcess(struct Process process);
void simulateBootSequence(struct Process processes[], int n);

int main() {
    struct Process processes[MAX_PROCESSES];

    initializeProcesses(processes);
    
    int n = 5; // In a real case, this could be determined dynamically
    sortProcesses(processes, n);
    printf("Processes sorted by priority:\n");
    displayProcesses(processes, n);
    
    printf("\nStarting boot sequence...\n");
    simulateBootSequence(processes, n);
    
    printf("Boot process completed successfully!\n");
    return 0;
}

void initializeProcesses(struct Process processes[]) {
    strcpy(processes[0].name, "Kernel");
    processes[0].pid = 1;
    processes[0].priority = 1;
    processes[0].bootTime = 0; // Booted first

    strcpy(processes[1].name, "Init");
    processes[1].pid = 2;
    processes[1].priority = 2;
    processes[1].bootTime = 5;

    strcpy(processes[2].name, "System Logger");
    processes[2].pid = 3;
    processes[2].priority = 3;
    processes[2].bootTime = 8;

    strcpy(processes[3].name, "Network Manager");
    processes[3].pid = 4;
    processes[3].priority = 4;
    processes[3].bootTime = 12;

    strcpy(processes[4].name, "User Space");
    processes[4].pid = 5;
    processes[4].priority = 5;
    processes[4].bootTime = 20;
}

void sortProcesses(struct Process processes[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].priority > processes[j + 1].priority) {
                struct Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void displayProcesses(struct Process processes[], int n) {
    printf("PID\tName\t\tPriority\tBoot Time\n");
    printf("---\t----\t\t--------\t---------\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%-15s\t%d\t\t%d sec\n", processes[i].pid, processes[i].name, processes[i].priority, processes[i].bootTime);
    }
}

void bootProcess(struct Process process) {
    printf("Booting %s (PID: %d) with priority %d...\n", process.name, process.pid, process.priority);
    sleep(process.bootTime); // Simulating the boot process with a delay
    printf("%s booted successfully!\n", process.name);
}

void simulateBootSequence(struct Process processes[], int n) {
    for (int i = 0; i < n; i++) {
        bootProcess(processes[i]);
    }
}