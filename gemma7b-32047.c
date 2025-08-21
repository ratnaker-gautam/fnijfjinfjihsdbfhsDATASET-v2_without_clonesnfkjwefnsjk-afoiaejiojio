//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

typedef struct process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} process;

void schedule(process *processes)
{
    int i, j, completed = 0, current_time = 0;
    processes[0].waiting_time = 0;
    processes[0].turn_around_time = processes[0].burst_time;

    for (i = 1; i < MAX_PROCESS; i++)
    {
        processes[i].waiting_time = current_time - processes[i].arrival_time;
        processes[i].turn_around_time = processes[i].waiting_time + processes[i].burst_time;
    }

    for (i = 0; completed < MAX_PROCESS; i++)
    {
        for (j = 0; j < MAX_PROCESS; j++)
        {
            if (processes[j].waiting_time < processes[i].waiting_time)
            {
                process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }

        processes[completed].waiting_time = -1;
        completed++;
    }
}

int main()
{
    process processes[MAX_PROCESS] = {
        {1, 0, 5, 0, 5},
        {2, 2, 4, 0, 4},
        {3, 4, 3, 0, 3},
        {4, 6, 2, 0, 2},
        {5, 8, 1, 0, 1}
    };

    schedule(processes);

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurn Around Time\n");
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}