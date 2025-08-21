//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure for a process
typedef struct process {
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int id;
} process;

// Function to create a new process
process* createProcess(int arrival_time, int burst_time, int priority, int id) {
    process* processPtr = (process*) malloc(sizeof(process));
    if (processPtr == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    
    processPtr->arrival_time = arrival_time;
    processPtr->burst_time = burst_time;
    processPtr->remaining_time = 0;
    processPtr->priority = priority;
    processPtr->id = id;
    
    return processPtr;
}

// Function to print a process
void printProcess(process* process) {
    printf("Arrival Time: %d\n", process->arrival_time);
    printf("Burst Time: %d\n", process->burst_time);
    printf("Remaining Time: %d\n", process->remaining_time);
    printf("Priority: %d\n", process->priority);
    printf("ID: %d\n", process->id);
}

// Function to calculate the turnaround time of a process
double calculateTurnaroundTime(process* process) {
    double turnaroundTime = 0.0;
    int remainingTime = process->burst_time;
    int totalTime = process->burst_time + process->arrival_time;
    
    while (remainingTime > 0) {
        int waitTime = (totalTime - process->arrival_time) - remainingTime;
        turnaroundTime += waitTime;
        remainingTime -= waitTime;
    }
    
    return turnaroundTime;
}

// Function to calculate the waiting time of a process
double calculateWaitingTime(process* process) {
    double waitingTime = 0.0;
    int remainingTime = process->burst_time;
    int totalTime = process->burst_time + process->arrival_time;
    
    while (remainingTime > 0) {
        int waitTime = totalTime - process->arrival_time - remainingTime;
        waitingTime += waitTime;
        remainingTime -= waitTime;
    }
    
    return waitingTime;
}

// Function to run a process
void runProcess(process* process) {
    process->remaining_time -= process->burst_time;
    printf("Process %d running with remaining time: %d.\n", process->id, process->remaining_time);
}

// Function to sort processes based on priority
void sortProcessesByPriority(process* processes, int numProcesses) {
    for (int i = 0; i < numProcesses - 1; i++) {
        for (int j = 0; j < numProcesses - i - 1; j++) {
            if (processes[j].priority < processes[j + 1].priority) {
                process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

// Function to get the next process to be run
process* getNextProcess(process* processes, int numProcesses) {
    process* nextProcess = processes;
    int nextProcessIndex = 0;
    
    while (nextProcessIndex < numProcesses) {
        if (nextProcess->remaining_time <= 0) {
            nextProcess = getNextProcess(processes, numProcesses);
            nextProcessIndex = 0;
        } else {
            nextProcessIndex++;
        }
    }
    
    return nextProcess;
}

// Function to run all the processes
void runAllProcesses(process* processes, int numProcesses) {
    process* nextProcess = getNextProcess(processes, numProcesses);
    
    while (nextProcess!= NULL) {
        runProcess(nextProcess);
        nextProcess = getNextProcess(processes, numProcesses);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator
    
    int numProcesses = 5;
    process* processes = (process*) malloc(numProcesses * sizeof(process));
    if (processes == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    
    for (int i = 0; i < numProcesses; i++) {
        processes[i].id = i;
        processes[i].arrival_time = rand() % 100;
        processes[i].burst_time = rand() % 100;
        processes[i].priority = rand() % 100;
    }
    
    sortProcessesByPriority(processes, numProcesses);
    
    printf("Processes: \n");
    for (int i = 0; i < numProcesses; i++) {
        printProcess(processes + i);
        printf("\n");
    }
    
    runAllProcesses(processes, numProcesses);
    
    printf("Turnaround Time: %f\n", calculateTurnaroundTime(processes + 0));
    printf("Waiting Time: %f\n", calculateWaitingTime(processes + 0));
    
    free(processes);
    return 0;
}