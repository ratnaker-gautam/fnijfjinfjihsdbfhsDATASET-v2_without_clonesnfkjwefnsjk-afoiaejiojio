//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct process
{
    char name[20];
    int arrival_time, burst_time, remaining_time, status;
} process;

void roundrobin(process *processes, int quantum)
{
    int i = 0, time = 0, completed = 0;
    processes[0].status = 1;
    while (!completed)
    {
        for (i = 0; i < MAX_PROCESS && processes[i].status == 0; i++)
        {
            processes[i].remaining_time--;
            if (processes[i].remaining_time == 0)
            {
                processes[i].status = 2;
                completed++;
            }
        }
        time++;
    }
}

int main()
{
    process processes[MAX_PROCESS];
    int i;

    for (i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].name[0] = 'A' + i;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].status = 0;
    }

    roundrobin(processes, 2);

    for (i = 0; i < MAX_PROCESS; i++)
    {
        printf("%s completed at time %d\n", processes[i].name, processes[i].arrival_time + processes[i].burst_time);
    }

    return 0;
}