//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void calculate_waiting_time(struct process *processes)
{
    processes->waiting_time = processes->arrival_time - processes->burst_time;
}

void calculate_turnaround_time(struct process *processes)
{
    processes->turnaround_time = processes->waiting_time + processes->burst_time;
}

void schedule(struct process *processes)
{
    int i, j, current_time = 0, quantum = 5;
    for (i = 0; i < MAX_PROCESSES; i++)
    {
        processes[i].waiting_time = -1;
        processes[i].turnaround_time = -1;
    }

    while (!processes[0].waiting_time)
    {
        for (j = 0; j < MAX_PROCESSES; j++)
        {
            if (processes[j].arrival_time <= current_time && processes[j].waiting_time != -1)
            {
                processes[j].waiting_time -= quantum;
                if (processes[j].waiting_time == 0)
                {
                    calculate_waiting_time(processes + j);
                    calculate_turnaround_time(processes + j);
                    printf("Process %d completed with waiting time %d and turnaround time %d\n", processes[j].id, processes[j].waiting_time, processes[j].turnaround_time);
                }
            }
        }

        current_time++;
    }
}

int main()
{
    struct process processes[MAX_PROCESSES];
    processes[0].id = 1;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 3;

    processes[1].id = 2;
    processes[1].arrival_time = 1;
    processes[1].burst_time = 4;

    processes[2].id = 3;
    processes[2].arrival_time = 2;
    processes[2].burst_time = 2;

    schedule(processes);

    return 0;
}