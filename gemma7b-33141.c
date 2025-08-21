//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5

typedef struct process
{
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;

process processes[MAX_PROCESS];

void schedule()
{
    // Round Robin Algorithm
    processes[0].waiting_time = 0;
    for (int i = 1; i < MAX_PROCESS; i++)
    {
        processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].burst_time;
    }

    // Calculate Turnaround Time
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }

    // Print Results
    printf("Process ID\tName\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int main()
{
    // Initialize Processes
    processes[0].pid = 1;
    strcpy(processes[0].name, "Romeo");
    processes[0].burst_time = 5;

    processes[1].pid = 2;
    strcpy(processes[1].name, "Juliet");
    processes[1].burst_time = 3;

    processes[2].pid = 3;
    strcpy(processes[2].name, "Benvolio");
    processes[2].burst_time = 4;

    processes[3].pid = 4;
    strcpy(processes[3].name, " Mercutio");
    processes[3].burst_time = 2;

    processes[4].pid = 5;
    strcpy(processes[4].name, "Tybalt");
    processes[4].burst_time = 6;

    // Schedule Processes
    schedule();

    return 0;
}