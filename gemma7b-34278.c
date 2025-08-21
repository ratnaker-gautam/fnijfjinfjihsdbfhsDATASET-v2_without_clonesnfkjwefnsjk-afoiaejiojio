//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

struct Process
{
    int pid;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
};

void roundRobin(struct Process *processes, int n)
{
    int i = 0;
    int time = 0;
    struct Process *currentProcess = processes;

    while (!processes[n - 1].completionTime)
    {
        time++;
        currentProcess->remainingTime--;

        if (currentProcess->remainingTime == 0)
        {
            currentProcess->completionTime = time;
            processes[i].remainingTime = processes[i].burstTime;
            i++;
            currentProcess = processes;
        }
    }
}

int main()
{
    struct Process processes[MAX] = {{1, 0, 5, 5, 0},
                                {2, 2, 4, 4, 0},
                                {3, 4, 3, 3, 0},
                                {4, 6, 2, 2, 0},
                                {5, 8, 1, 1, 0}};

    roundRobin(processes, 5);

    for (int i = 0; i < 5; i++)
    {
        printf("Process ID: %d, Completion Time: %d\n", processes[i].pid, processes[i].completionTime);
    }

    return 0;
}