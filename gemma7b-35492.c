//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

struct process
{
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void schedule(struct process *processes)
{
    int i, j, time = 0, quantum = 3;
    processes[0].waiting_time = 0;

    for (i = 1; i < MAX_PROCESS; i++)
    {
        processes[i].waiting_time = time;
        time += processes[i].burst_time;
    }

    time = processes[0].waiting_time;

    for (i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].turnaround_time = time + processes[i].burst_time;
        time += processes[i].burst_time;
    }

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main()
{
    struct process processes[MAX_PROCESS] =
    {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 4, 0, 0}
    };

    schedule(processes);

    return 0;
}