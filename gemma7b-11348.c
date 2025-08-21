//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

typedef struct Process
{
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
} Process;

void schedule(Process *processes, int num_processes)
{
    int i, j, current_time = 0, completed = 0;

    for (i = 0; i < num_processes; i++)
    {
        processes[i].remaining_time = processes[i].burst_time;
    }

    while (!completed)
    {
        for (i = 0; i < num_processes; i++)
        {
            if (processes[i].remaining_time > 0 && processes[i].arrival_time <= current_time)
            {
                processes[i].remaining_time--;
                current_time++;

                if (processes[i].remaining_time == 0)
                {
                    completed++;
                    printf("Process %d completed at time %d\n", processes[i].id, current_time);
                }
            }
        }

        current_time++;
    }

    printf("All processes completed.\n");
}

int main()
{
    Process processes[MAX_PROCESS] = {
        {1, 0, 5, 5},
        {2, 2, 4, 4},
        {3, 4, 3, 3},
        {4, 6, 2, 2},
        {5, 8, 1, 1}
    };

    schedule(processes, MAX_PROCESS);

    return 0;
}