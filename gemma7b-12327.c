//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESS 10

struct Process
{
    int pid;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int status;
};

void roundrobin(struct Process processes[], int n)
{
    int current_process = 0;
    int time_quantum = 5;

    while (!processes[n - 1].status)
    {
        processes[current_process].waiting_time++;

        if (processes[current_process].burst_time > 0)
        {
            processes[current_process].burst_time--;
            processes[current_process].waiting_time--;
        }

        current_process = (current_process + 1) % n;

        sleep(time_quantum);
    }
}

int main()
{
    struct Process processes[MAX_PROCESS];

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 5 + 1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].status = 0;
    }

    roundrobin(processes, MAX_PROCESS);

    for (int i = 0; i < MAX_PROCESS; i++)
    {
        printf("Process %d: ", processes[i].pid);
        printf("Waiting Time: %d, Turnaround Time: %d\n", processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}