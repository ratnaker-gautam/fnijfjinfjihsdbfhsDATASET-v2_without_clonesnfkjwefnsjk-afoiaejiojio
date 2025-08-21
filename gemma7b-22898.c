//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

struct process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void calculate_waiting_time(struct process *processes)
{
    int i;
    for (i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].waiting_time = processes[i].arrival_time - processes[i].burst_time;
    }
}

void calculate_turnaround_time(struct process *processes)
{
    int i;
    for (i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

int main()
{
    struct process processes[MAX_PROCESS] =
    {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 3, 3, 0, 0},
        {4, 4, 2, 0, 0},
        {5, 5, 6, 0, 0}
    };

    calculate_waiting_time(processes);
    calculate_turnaround_time(processes);

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}