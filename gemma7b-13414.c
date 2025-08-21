//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_SCHEDULE_SIZE 20

typedef struct Process
{
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process processes[MAX_PROCESSES];
int schedule[MAX_SCHEDULE_SIZE];
int current_time = 0;
int next_process_id = 0;

void schedule_process(Process *process)
{
    schedule[current_time] = process->process_id;
    current_time++;
    process->waiting_time++;
    process->turnaround_time = current_time - process->arrival_time;
}

void simulate_cpu()
{
    Process *process = NULL;
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].arrival_time == current_time)
        {
            process = &processes[i];
            schedule_process(process);
        }
    }

    if (process)
    {
        process->execution_time--;
        if (process->execution_time == 0)
        {
            printf("Process %d completed.\n", process->process_id);
            next_process_id++;
        }
    }
}

int main()
{
    int i;

    // Create processes
    for (i = 0; i < MAX_PROCESSES; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_SCHEDULE_SIZE;
        processes[i].execution_time = rand() % MAX_SCHEDULE_SIZE;
    }

    // Simulate CPU
    for (i = 0; i < MAX_SCHEDULE_SIZE; i++)
    {
        simulate_cpu();
    }

    return 0;
}