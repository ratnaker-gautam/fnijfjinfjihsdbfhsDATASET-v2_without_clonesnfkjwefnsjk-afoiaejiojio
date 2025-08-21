//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scientific
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_PROCESS 10
#define Quantum 4

typedef struct Process
{
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int remaining_time;
} Process;

void round_robin(Process *processes, int num_processes)
{
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed)
    {
        for (i = 0; i < num_processes; i++)
        {
            if (processes[i].remaining_time > 0)
            {
                processes[i].remaining_time--;
                current_time++;

                if (processes[i].remaining_time == 0)
                {
                    completed = 1;
                    printf("Process %d (%s) completed.\n", processes[i].pid, processes[i].name);
                }
            }
        }

        current_time++;
    }
}

int main()
{
    Process processes[MAX_PROCESS];

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].remaining_time = processes[i].burst_time;
    }

    round_robin(processes, MAX_PROCESS);

    return 0;
}