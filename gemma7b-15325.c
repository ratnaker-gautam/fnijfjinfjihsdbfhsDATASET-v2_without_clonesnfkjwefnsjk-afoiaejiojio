//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 10
#define MAX_TIME 10

typedef struct process
{
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} process;

process processes[MAX_PROCESS];

void calculate_waiting_time(int i)
{
    processes[i].waiting_time = 0;
    for (int j = 0; j < i; j++)
    {
        if (processes[j].arrival_time < processes[i].arrival_time)
        {
            processes[i].waiting_time++;
        }
    }
}

void calculate_turnaround_time(int i)
{
    processes[i].turnaround_time = processes[i].execution_time + processes[i].waiting_time;
}

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create processes
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_TIME;
        processes[i].execution_time = rand() % MAX_TIME;
    }

    // Calculate waiting time for each process
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        calculate_waiting_time(i);
    }

    // Calculate turnaround time for each process
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        calculate_turnaround_time(i);
    }

    // Print the results
    printf("Process ID\tArrival Time\tExecution Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}