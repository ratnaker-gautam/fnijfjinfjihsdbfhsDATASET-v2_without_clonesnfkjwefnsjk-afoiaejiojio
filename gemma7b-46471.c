//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_TIME 10

struct Process
{
    int process_id;
    int arrival_time;
    int execution_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_waiting_time(struct Process *process)
{
    process->waiting_time = process->arrival_time - process->execution_time;
}

void calculate_turn_around_time(struct Process *process)
{
    process->turn_around_time = process->waiting_time + process->execution_time;
}

int main()
{
    struct Process processes[MAX_PROCESSES];

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        processes[i].process_id = i + 1;
        processes[i].arrival_time = rand() % MAX_TIME;
        processes[i].execution_time = rand() % MAX_TIME;
    }

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        calculate_waiting_time(&processes[i]);
        calculate_turn_around_time(&processes[i]);
    }

    printf("Process ID\tArrival Time\tExecution Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].execution_time, processes[i].waiting_time, processes[i].turn_around_time);
    }

    return 0;
}