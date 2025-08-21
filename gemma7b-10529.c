//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSORS 4

typedef struct Process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_cpu_time(Process *process)
{
    process->waiting_time = process->arrival_time - process->burst_time;
    process->turn_around_time = process->waiting_time + process->burst_time;
}

void round_robin(Process *processes, int num_processes)
{
    int current_time = 0;
    int i = 0;
    int completed = 0;

    while (!completed)
    {
        for (i = 0; i < num_processes; i++)
        {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0)
            {
                processes[i].burst_time--;
                current_time++;
            }
        }

        completed = 1;
        for (i = 0; i < num_processes; i++)
        {
            if (processes[i].burst_time > 0)
            {
                completed = 0;
            }
        }
    }
}

int main()
{
    Process processes[MAX_PROCESSORS] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0}
    };

    int num_processes = 4;

    round_robin(processes, num_processes);

    for (int i = 0; i < num_processes; i++)
    {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}