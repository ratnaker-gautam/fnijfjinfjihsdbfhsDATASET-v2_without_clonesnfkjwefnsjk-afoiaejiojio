//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_SCHEDULE_SIZE 10

typedef struct Process
{
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void roundrobin(Process processes[], int processes_count)
{
    int current_process = 0;
    int time_quantum = 0;

    while (processes_count > 0)
    {
        printf("Process %d is running...\n", processes[current_process].process_id);
        time_quantum++;
        processes[current_process].waiting_time--;

        if (processes[current_process].waiting_time == 0)
        {
            processes_count--;
            printf("Process %d has finished.\n", processes[current_process].process_id);
            current_process = (current_process + 1) % processes_count;
        }
    }
}

int main()
{
    Process processes[MAX_PROCESSES];
    int processes_count = 0;

    // Create a number of processes
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 10 + 1;
        processes[i].waiting_time = processes[i].burst_time;
        processes[i].turnaround_time = 0;
    }

    processes_count = MAX_PROCESSES;

    // Round robin scheduling algorithm
    roundrobin(processes, processes_count);

    // Print the results
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        printf("Process %d: ", processes[i].process_id);
        printf("Waiting Time: %d, Turnaround Time: %d\n", processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}