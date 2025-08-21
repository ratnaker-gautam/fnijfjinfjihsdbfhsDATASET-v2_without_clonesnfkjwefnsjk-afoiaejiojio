//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_QUEUE_SIZE 10

typedef struct Process
{
    int process_id;
    char name[20];
    int arrival_time;
    int service_time;
    int remaining_time;
    int status;
} Process;

void initialize_processes(Process *processes)
{
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].arrival_time = rand() % MAX_QUEUE_SIZE;
        processes[i].service_time = rand() % MAX_QUEUE_SIZE;
        processes[i].remaining_time = processes[i].service_time;
        processes[i].status = 0;
    }
}

void simulate_round_robin(Process *processes)
{
    int current_time = 0;
    int quantum = 2;
    int i = 0;

    while (!processes[i].status)
    {
        current_time++;

        if (processes[i].remaining_time > 0)
        {
            processes[i].remaining_time--;
        }

        if (processes[i].remaining_time == 0)
        {
            processes[i].status = 1;
        }

        if (current_time % quantum == 0)
        {
            i = (i + 1) % MAX_PROCESS;
        }
    }
}

int main()
{
    Process processes[MAX_PROCESS];
    initialize_processes(processes);
    simulate_round_robin(processes);

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        if (processes[i].status)
        {
            printf("Process %d completed.\n", processes[i].process_id);
        }
    }

    return 0;
}