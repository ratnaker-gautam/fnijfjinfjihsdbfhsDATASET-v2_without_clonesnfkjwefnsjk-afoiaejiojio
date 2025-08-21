//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

typedef struct process
{
    int process_id;
    char name[20];
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
} process;

void round_robin(process *processes, int num_processes)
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
                processes[i].waiting_time++;
                processes[i].burst_time--;
                current_time++;

                if (processes[i].burst_time == 0)
                {
                    completed = 1;
                    processes[i].turn_around_time = current_time - processes[i].arrival_time;
                }
            }
        }

        current_time++;
    }
}

int main()
{
    process processes[MAX_PROCESSES];

    // Create processes
    processes[0].process_id = 1;
    strcpy(processes[0].name, "Process A");
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;

    processes[1].process_id = 2;
    strcpy(processes[1].name, "Process B");
    processes[1].arrival_time = 2;
    processes[1].burst_time = 4;

    processes[2].process_id = 3;
    strcpy(processes[2].name, "Process C");
    processes[2].arrival_time = 4;
    processes[2].burst_time = 3;

    processes[3].process_id = 4;
    strcpy(processes[3].name, "Process D");
    processes[3].arrival_time = 6;
    processes[3].burst_time = 2;

    processes[4].process_id = 5;
    strcpy(processes[4].name, "Process E");
    processes[4].arrival_time = 8;
    processes[4].burst_time = 1;

    // Round robin scheduling
    round_robin(processes, MAX_PROCESSES);

    // Print results
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        printf("Process ID: %d, Name: %s, Arrival Time: %d, Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].name, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}