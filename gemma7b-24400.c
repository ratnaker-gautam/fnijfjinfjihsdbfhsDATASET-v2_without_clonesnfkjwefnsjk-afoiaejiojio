//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Process
{
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turn_around_time;
};

void calculate_waiting_time(struct Process *process)
{
    process->waiting_time = process->arrival_time - process->burst_time;
}

void calculate_turn_around_time(struct Process *process)
{
    process->turn_around_time = process->waiting_time + process->burst_time;
}

void main()
{
    struct Process process[MAX];

    // Initialize the processes
    process[0].process_id = 1;
    process[0].arrival_time = 0;
    process[0].burst_time = 5;

    process[1].process_id = 2;
    process[1].arrival_time = 2;
    process[1].burst_time = 4;

    process[2].process_id = 3;
    process[2].arrival_time = 3;
    process[2].burst_time = 6;

    process[3].process_id = 4;
    process[3].arrival_time = 4;
    process[3].burst_time = 3;

    process[4].process_id = 5;
    process[4].arrival_time = 5;
    process[4].burst_time = 2;

    // Calculate the waiting time and turn around time for each process
    for (int i = 0; i < MAX; i++)
    {
        calculate_waiting_time(&process[i]);
        calculate_turn_around_time(&process[i]);
    }

    // Print the results
    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurn Around Time\n");
    for (int i = 0; i < MAX; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", process[i].process_id, process[i].arrival_time, process[i].burst_time, process[i].waiting_time, process[i].turn_around_time);
    }
}