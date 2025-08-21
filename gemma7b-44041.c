//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5

struct process {
    int process_id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void calculate_statistics(struct process *processes)
{
    int total_waiting_time = 0;
    int total_turnaround_time = 0;

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }

    printf("Total Waiting Time: %d\n", total_waiting_time);
    printf("Total Turnaround Time: %d\n", total_turnaround_time);
}

int main()
{
    struct process processes[MAX_PROCESSES];

    // Initialize processes
    processes[0].process_id = 1;
    processes[0].burst_time = 5;
    processes[0].waiting_time = 0;
    processes[0].turnaround_time = 0;

    processes[1].process_id = 2;
    processes[1].burst_time = 3;
    processes[1].waiting_time = 0;
    processes[1].turnaround_time = 0;

    processes[2].process_id = 3;
    processes[2].burst_time = 8;
    processes[2].waiting_time = 0;
    processes[2].turnaround_time = 0;

    processes[3].process_id = 4;
    processes[3].burst_time = 6;
    processes[3].waiting_time = 0;
    processes[3].turnaround_time = 0;

    processes[4].process_id = 5;
    processes[4].burst_time = 4;
    processes[4].waiting_time = 0;
    processes[4].turnaround_time = 0;

    // Calculate statistics
    calculate_statistics(processes);

    return 0;
}