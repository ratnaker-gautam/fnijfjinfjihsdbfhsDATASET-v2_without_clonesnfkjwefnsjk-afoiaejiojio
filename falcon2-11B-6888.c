//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_WAIT_TIME 100

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int waitTime;
    int cpuTime;
};

struct Process processes[MAX_PROCESSES];
int numProcesses = 0;

void insertProcess(int pid, int arrivalTime, int burstTime) {
    struct Process *p = &processes[numProcesses];
    p->pid = pid;
    p->arrivalTime = arrivalTime;
    p->burstTime = burstTime;
    p->waitTime = 0;
    p->cpuTime = 0;
    numProcesses++;
}

void printProcesses() {
    printf("PID\tArrival Time\tBurst Time\tWait Time\tCPU Time\n");
    for (int i = 0; i < numProcesses; i++) {
        struct Process *p = &processes[i];
        printf("%d\t%d\t%d\t%d\t%d\n", p->pid, p->arrivalTime, p->burstTime, p->waitTime, p->cpuTime);
    }
}

void runProcess(int pid) {
    struct Process *p = &processes[pid];
    p->waitTime = p->arrivalTime - p->cpuTime;
    p->cpuTime += p->burstTime;
    p->waitTime += p->burstTime;
    if (p->waitTime > MAX_WAIT_TIME) {
        p->waitTime = MAX_WAIT_TIME;
    }
    if (p->cpuTime > p->burstTime) {
        p->cpuTime = p->burstTime;
    }
    printf("Process %d finished with CPU time %d.\n", pid, p->cpuTime);
}

void schedule() {
    int minWaitTime = MAX_WAIT_TIME;
    int minWaitPid = -1;
    for (int i = 0; i < numProcesses; i++) {
        struct Process *p = &processes[i];
        if (p->waitTime < minWaitTime) {
            minWaitTime = p->waitTime;
            minWaitPid = p->pid;
        }
    }
    if (minWaitPid!= -1) {
        runProcess(minWaitPid);
    }
}

int main() {
    srand(time(NULL));

    insertProcess(1, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(2, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(3, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(4, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(5, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(6, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(7, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(8, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(9, rand() % 100 + 1, rand() % 100 + 1);
    insertProcess(10, rand() % 100 + 1, rand() % 100 + 1);

    printf("Initial process information:\n");
    printProcesses();

    while (numProcesses > 0) {
        schedule();
    }

    printf("Final process information:\n");
    printProcesses();

    return 0;
}