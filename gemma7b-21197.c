//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct process {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int status;
};

void roundrobin(struct process *processes)
{
    int i = 0;
    int time_quantum = 2;
    int current_time = 0;

    while (!processes[i].status)
    {
        if (processes[i].arrival_time <= current_time)
        {
            processes[i].remaining_time -= time_quantum;

            if (processes[i].remaining_time == 0)
            {
                processes[i].status = 1;
            }
        }

        current_time++;

        if (i == MAX_PROCESS - 1)
        {
            i = 0;
        }
        else
        {
            i++;
        }
    }
}

int main()
{
    struct process processes[MAX_PROCESS] = {
        {1, 0, 5, 5, 0},
        {2, 2, 4, 4, 0},
        {3, 4, 3, 3, 0},
        {4, 6, 2, 2, 0},
        {5, 8, 1, 1, 0}
    };

    roundrobin(processes);

    printf("Process Completion Order:\n");
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process %d completed at time %d\n", processes[i].id, processes[i].status);
    }

    return 0;
}