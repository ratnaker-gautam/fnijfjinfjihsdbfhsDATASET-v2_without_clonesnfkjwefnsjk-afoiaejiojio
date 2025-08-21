//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20
#define MAX_PRIORITY 10
#define MAX_BURST_TIME 50

typedef struct {
    int processID;
    char processName[MAX_PROCESS_NAME];
    int priority;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
} Process;

typedef struct {
    int currentTime;
    int quantum;
    Process *processes[MAX_PROCESSES];
} CPU;

void initializeCPU(CPU *cpu) {
    cpu->currentTime = 0;
    cpu->quantum = 2;

    for (int i = 0; i < MAX_PROCESSES; i++) {
        cpu->processes[i] = NULL;
    }
}

void addProcess(CPU *cpu, int processID, char *processName, int priority, int burstTime) {
    Process *process = (Process *)malloc(sizeof(Process));

    process->processID = processID;
    strcpy(process->processName, processName);
    process->priority = priority;
    process->burstTime = burstTime;
    process->waitingTime = 0;
    process->turnaroundTime = 0;

    cpu->processes[cpu->currentTime % MAX_PROCESSES] = process;
}

void executeRoundRobin(CPU *cpu) {
    int completedProcesses = 0;
    int currentProcessIndex = cpu->currentTime % MAX_PROCESSES;

    while (completedProcesses < MAX_PROCESSES) {
        if (cpu->processes[currentProcessIndex]!= NULL && cpu->processes[currentProcessIndex]->burstTime > 0) {
            if (cpu->processes[currentProcessIndex]->burstTime > cpu->quantum) {
                cpu->processes[currentProcessIndex]->burstTime -= cpu->quantum;
                cpu->processes[currentProcessIndex]->waitingTime += cpu->quantum;
            } else {
                cpu->processes[currentProcessIndex]->burstTime = 0;
                cpu->processes[currentProcessIndex]->waitingTime += cpu->processes[currentProcessIndex]->burstTime;
                completedProcesses++;
            }
        } else {
            currentProcessIndex = (currentProcessIndex + 1) % MAX_PROCESSES;
        }
    }

    cpu->currentTime++;
}

void displayProcesses(CPU *cpu) {
    printf("Process ID\tProcess Name\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (cpu->processes[i]!= NULL) {
            printf("%d\t%s\t%d\t%d\t%d\t%d\n", cpu->processes[i]->processID, cpu->processes[i]->processName, cpu->processes[i]->priority, cpu->processes[i]->burstTime, cpu->processes[i]->waitingTime, cpu->processes[i]->turnaroundTime);
        }
    }
}

int main() {
    CPU cpu;
    initializeCPU(&cpu);

    addProcess(&cpu, 1, "Process 1", 5, 10);
    addProcess(&cpu, 2, "Process 2", 3, 5);
    addProcess(&cpu, 3, "Process 3", 8, 20);

    executeRoundRobin(&cpu);

    displayProcesses(&cpu);

    return 0;
}