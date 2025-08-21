//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define quantum 2

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void roundRobin(struct process *processes, int n)
{
    int current_time = 0;
    int i = 0;
    processes[n - 1].waiting_time = 0;

    while (processes[n - 1].waiting_time != MAX_PROCESS)
    {
        for (i = 0; i < n; i++)
        {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0)
            {
                processes[i].burst_time--;
                processes[i].waiting_time++;
            }
        }

        current_time++;
    }
}

int main()
{
    struct process processes[MAX_PROCESS] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 1, 0, 0}
    };

    roundRobin(processes, MAX_PROCESS);

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process %d: Waiting Time = %d, Turnaround Time = %d\n", processes[i].id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}