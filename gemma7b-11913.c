//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process
{
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void roundrobin(Process *processes, int quantum)
{
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed)
    {
        for (i = 0; i < MAX_PROCESS && processes[i].burst_time > 0; i++)
        {
            processes[i].waiting_time++;
            processes[i].burst_time--;

            if (processes[i].burst_time == 0)
            {
                completed = 1;
                processes[i].turnaround_time = current_time + processes[i].waiting_time;
            }
        }

        current_time++;
    }
}

int main()
{
    Process processes[MAX_PROCESS] = {
        {1, "Process A", 5, 0, 0},
        {2, "Process B", 3, 0, 0},
        {3, "Process C", 4, 0, 0},
        {4, "Process D", 2, 0, 0},
        {5, "Process E", 6, 0, 0}
    };

    int quantum = 2;

    roundrobin(processes, quantum);

    printf("Process ID\tName\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].process_id, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}