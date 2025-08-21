//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_Quantum 3

typedef struct Process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completed;
} Process;

Process processes[MAX_PROCESS];

void initializeProcesses()
{
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].process_id = i;
        processes[i].arrival_time = rand() % 10;
        processes[i].burst_time = rand() % 5;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].completed = 0;
    }
}

void schedule()
{
    int current_time = 0;
    int quantum = MAX_Quantum;

    while (!completedAll())
    {
        for (int i = 0; i < MAX_PROCESS; i++)
        {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0)
            {
                processes[i].remaining_time--;
                current_time++;
            }
        }

        if (quantum == MAX_Quantum)
        {
            for (int i = 0; i < MAX_PROCESS; i++)
            {
                if (processes[i].remaining_time == 0)
                {
                    processes[i].completed = 1;
                }
            }
        }

        quantum--;
    }
}

void completedAll()
{
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        if (!processes[i].completed)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    initializeProcesses();
    schedule();

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process ID: %d, Completion Time: %d\n", processes[i].process_id, processes[i].completed);
    }

    return 0;
}