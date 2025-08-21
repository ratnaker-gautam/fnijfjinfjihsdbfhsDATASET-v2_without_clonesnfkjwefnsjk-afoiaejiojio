//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10

typedef struct Process
{
    int process_id;
    char name[20];
    int arrival_time;
    int service_time;
    int completion_time;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_completion_time(Process *process)
{
    process->completion_time = process->arrival_time + process->service_time;
}

void calculate_waiting_time(Process *process)
{
    process->waiting_time = process->arrival_time - process->completion_time;
}

void calculate_turn_around_time(Process *process)
{
    process->turn_around_time = process->waiting_time + process->service_time;
}

void schedule_process(Process *process)
{
    printf("Process ID: %d, Name: %s, Arrival Time: %d, Service Time: %d, Completion Time: %d, Waiting Time: %d, Turnaround Time: %d\n", process->process_id, process->name, process->arrival_time, process->service_time, process->completion_time, process->waiting_time, process->turn_around_time);
}

int main()
{
    Process processes[MAX_PROCESS];
    int i;

    // Initialize processes
    for (i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % 10;
        processes[i].service_time = rand() % 5;
    }

    // Calculate completion time, waiting time, and turn-around time for each process
    for (i = 0; i < MAX_PROCESS; i++)
    {
        calculate_completion_time(&processes[i]);
        calculate_waiting_time(&processes[i]);
        calculate_turn_around_time(&processes[i]);
    }

    // Schedule processes
    for (i = 0; i < MAX_PROCESS; i++)
    {
        schedule_process(&processes[i]);
    }

    return 0;
}