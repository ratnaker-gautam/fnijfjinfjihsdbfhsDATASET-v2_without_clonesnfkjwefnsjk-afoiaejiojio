//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 5
#define MAX_SCHEDULE_SIZE 10

struct Process {
    int process_id;
    char name[20];
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int status;
};

void roundrobin(struct Process processes[], int num_processes)
{
    int current_process = 0;
    int time_quantum = 2;

    while (!processes[current_process].status)
    {
        printf("Process %d is running...\n", processes[current_process].process_id);

        processes[current_process].waiting_time--;
        processes[current_process].turnaround_time++;

        time_quantum--;

        if (time_quantum == 0)
        {
            current_process = (current_process + 1) % num_processes;
            time_quantum = 2;
        }
    }
}

int main()
{
    struct Process processes[MAX_PROCESSES] = {
        {1, "A", 5, 0, 0, 0},
        {2, "B", 3, 0, 0, 0},
        {3, "C", 4, 0, 0, 0},
        {4, "D", 2, 0, 0, 0},
        {5, "E", 6, 0, 0, 0}
    };

    roundrobin(processes, 5);

    printf("\n");

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        printf("Process %d: ", processes[i].process_id);
        printf("Waiting Time: %d, ", processes[i].waiting_time);
        printf("Turnaround Time: %d\n", processes[i].turnaround_time);
    }

    return 0;
}