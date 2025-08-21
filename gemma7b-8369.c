//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define ROUND_robin_SIZE 3

// Structure to store process information
typedef struct Process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

// Function to compare processes
int compare(Process a, Process b)
{
    return a.arrival_time - b.arrival_time;
}

// Function to calculate waiting time and turnaround time
void calculate_times(Process *process)
{
    process->waiting_time = process->arrival_time - process->burst_time;
    process->turnaround_time = process->waiting_time + process->burst_time;
}

// Round robin scheduling algorithm
void round_robin(Process *processes)
{
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed)
    {
        for (i = 0; i < ROUND_robin_SIZE && processes[i].arrival_time <= current_time; i++)
        {
            processes[i].waiting_time--;
            if (processes[i].waiting_time == 0)
            {
                completed = 1;
                processes[i].turnaround_time = current_time;
            }
        }

        current_time++;
    }
}

int main()
{
    Process processes[MAX_PROCESS] = {{1, 0, 5, 0, 0},
                              {2, 2, 4, 0, 0},
                              {3, 3, 3, 0, 0},
                              {4, 4, 2, 0, 0},
                              {5, 5, 6, 0, 0}};

    calculate_times(processes);
    round_robin(processes);

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process ID: %d, Waiting Time: %d, Turnaround Time: %d\n", processes[i].process_id, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}