//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROC 10

typedef struct Process
{
    int pid;
    char name[20];
    int cpu_burst;
    int waiting_time;
    int turn_around_time;
} Process;

void calculate_cpu_burst(Process *process)
{
    process->waiting_time = 0;
    process->turn_around_time = process->cpu_burst;
}

void simulate_cpu_scheduling(Process *processes)
{
    int quantum = 5;
    int current_process = 0;
    int time_quantum = 0;

    while (!processes[current_process].waiting_time)
    {
        time_quantum++;

        if (time_quantum % quantum == 0)
        {
            processes[current_process].waiting_time--;
            current_process = (current_process + 1) % MAX_PROC;
        }
    }

    printf("Process Scheduling Results:\n");
    for (int i = 0; i < MAX_PROC; i++)
    {
        printf("Process ID: %d, Name: %s, CPU Burst: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].pid, processes[i].name, processes[i].cpu_burst, processes[i].waiting_time, processes[i].turn_around_time);
    }
}

int main()
{
    Process processes[MAX_PROC];

    for (int i = 0; i < MAX_PROC; i++)
    {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].cpu_burst = rand() % 10;
    }

    calculate_cpu_burst(processes);
    simulate_cpu_scheduling(processes);

    return 0;
}