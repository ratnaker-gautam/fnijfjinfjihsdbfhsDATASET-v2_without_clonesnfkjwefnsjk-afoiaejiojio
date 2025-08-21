//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct process
{
    int pid;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_waiting_time(struct process *processes)
{
    int i = 0;
    processes[i].waiting_time = 0;
    for (i = 1; i < MAX_PROCESS; i++)
    {
        processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].burst_time;
    }
}

void calculate_turn_around_time(struct process *processes)
{
    int i = 0;
    processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
    for (i = 1; i < MAX_PROCESS; i++)
    {
        processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

int main()
{
    struct process processes[MAX_PROCESS] = {{1, 0, 5, 0, 0},
                               {2, 2, 4, 0, 0},
                               {3, 4, 3, 0, 0},
                               {4, 6, 2, 0, 0},
                               {5, 8, 6, 0, 0}};

    calculate_waiting_time(processes);
    calculate_turn_around_time(processes);

    int i = 0;
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurn Around Time\n");
    for (i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}