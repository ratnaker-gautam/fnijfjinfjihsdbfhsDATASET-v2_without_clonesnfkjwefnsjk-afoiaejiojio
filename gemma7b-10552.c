//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_PROCESS 5

typedef struct Process
{
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void calculate_waiting_time(Process *process)
{
    process->waiting_time = process->burst_time - 1;
}

void calculate_turnaround_time(Process *process)
{
    process->turnaround_time = process->waiting_time + process->burst_time;
}

int main()
{
    Process processes[MAX_PROCESS];

    // Initialize processes
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 5 + 1;
    }

    // Calculate waiting and turnaround time for each process
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        calculate_waiting_time(&processes[i]);
        calculate_turnaround_time(&processes[i]);
    }

    // Print processes
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process ID: %d\n", processes[i].process_id);
        printf("Name: %s\n", processes[i].name);
        printf("Burst Time: %d\n", processes[i].burst_time);
        printf("Waiting Time: %d\n", processes[i].waiting_time);
        printf("Turnaround Time: %d\n", processes[i].turnaround_time);
        printf("\n");
    }

    return 0;
}