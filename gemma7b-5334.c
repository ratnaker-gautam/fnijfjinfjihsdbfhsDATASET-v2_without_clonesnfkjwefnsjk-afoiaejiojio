//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct process
{
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turn_around_time;
    int status;
};

void schedule(struct process* processes)
{
    int i = 0;
    processes[i].status = 1;
    for (i = 0; i < MAX_PROCESS; i++)
    {
        if (processes[i].status == 1)
        {
            processes[i].waiting_time++;
            processes[i].turn_around_time = processes[i].waiting_time + processes[i].cpu_burst;
            processes[i].status = 2;
        }
    }
}

int main()
{
    struct process processes[MAX_PROCESS];

    // Initialize processes
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].cpu_burst = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].turn_around_time = 0;
        processes[i].status = 0;
    }

    // Simulate CPU scheduling
    int time = 0;
    while (!processes[MAX_PROCESS - 1].status)
    {
        time++;
        schedule(processes);
    }

    // Print results
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process %d: ", processes[i].pid);
        printf("Waiting Time = %d, Turnaround Time = %d\n", processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}