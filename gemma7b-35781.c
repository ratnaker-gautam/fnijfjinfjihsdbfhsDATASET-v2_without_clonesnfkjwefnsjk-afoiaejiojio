//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

struct process
{
    int pid;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void calculate_waiting_time(struct process *p)
{
    p->waiting_time = p->arrival_time - p->burst_time;
}

void calculate_turnaround_time(struct process *p)
{
    p->turnaround_time = p->waiting_time + p->burst_time;
}

void schedule(struct process *p)
{
    // Round Robin Scheduling Algorithm
    int current_time = 0;
    int i = 0;
    while (current_time < p->turnaround_time)
    {
        if (p->arrival_time <= current_time && p->burst_time > 0)
        {
            p->burst_time--;
            current_time++;
        }
        i++;
    }

    // Calculate average waiting time and turnaround time
    float average_waiting_time = 0;
    float average_turnaround_time = 0;
    for (i = 0; i < MAX_PROCESS; i++)
    {
        average_waiting_time += p[i].waiting_time;
        average_turnaround_time += p[i].turnaround_time;
    }

    average_waiting_time /= MAX_PROCESS;
    average_turnaround_time /= MAX_PROCESS;

    printf("Average waiting time: %f\n", average_waiting_time);
    printf("Average turnaround time: %f\n", average_turnaround_time);
}

int main()
{
    struct process p[MAX_PROCESS];

    // Initialize processes
    p[0].pid = 1;
    p[0].arrival_time = 0;
    p[0].burst_time = 5;

    p[1].pid = 2;
    p[1].arrival_time = 2;
    p[1].burst_time = 4;

    p[2].pid = 3;
    p[2].arrival_time = 3;
    p[2].burst_time = 3;

    p[3].pid = 4;
    p[3].arrival_time = 4;
    p[3].burst_time = 2;

    p[4].pid = 5;
    p[4].arrival_time = 5;
    p[4].burst_time = 1;

    // Calculate waiting time and turnaround time
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        calculate_waiting_time(&p[i]);
        calculate_turnaround_time(&p[i]);
    }

    // Schedule processes
    schedule(p);

    return 0;
}