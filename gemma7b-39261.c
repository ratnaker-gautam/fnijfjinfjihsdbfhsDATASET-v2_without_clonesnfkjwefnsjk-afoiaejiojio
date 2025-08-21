//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5

struct Process {
    int process_id;
    int arrival_time;
    int service_time;
    int completion_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_process_statistics(struct Process *processes)
{
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].completion_time = processes[i].arrival_time + processes[i].service_time;
        processes[i].waiting_time = processes[i].arrival_time - processes[i].completion_time;
        processes[i].turn_around_time = processes[i].waiting_time + processes[i].service_time;
    }
}

void main()
{
    struct Process processes[MAX_PROCESS];

    // Generate random arrival and service times for each process
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].arrival_time = rand() % 10;
        processes[i].service_time = rand() % 5;
    }

    // Calculate process statistics
    calculate_process_statistics(processes);

    // Print process statistics
    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process ID: %d\n", processes[i].process_id);
        printf("Arrival Time: %d\n", processes[i].arrival_time);
        printf("Service Time: %d\n", processes[i].service_time);
        printf("Completion Time: %d\n", processes[i].completion_time);
        printf("Waiting Time: %d\n", processes[i].waiting_time);
        printf("Turnaround Time: %d\n", processes[i].turn_around_time);
        printf("\n");
    }
}