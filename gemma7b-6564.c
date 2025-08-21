//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 5

typedef struct Process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} Process;

void roundrobin(Process processes[], int num_processes)
{
    int current_time = 0;
    int quantum = 5;
    int i = 0;

    processes[0].waiting_time = 0;

    while (!processes[num_processes - 1].waiting_time)
    {
        for (i = 0; i < num_processes; i++)
        {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0)
            {
                processes[i].burst_time--;
                processes[i].waiting_time++;
            }
        }

        current_time++;

        if (current_time % quantum == 0)
        {
            printf("Time slice elapsed: %d\n", current_time);
        }
    }

    printf("Process Scheduling Complete\n");
}

int main()
{
    Process processes[MAX_PROCESSES] =
    {
        {1, 0, 8, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 6, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 3, 0, 0}
    };

    roundrobin(processes, MAX_PROCESSES);

    return 0;
}