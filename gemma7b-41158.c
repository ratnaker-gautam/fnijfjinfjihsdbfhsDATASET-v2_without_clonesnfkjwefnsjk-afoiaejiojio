//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESS 5
#define MAX_Quantum 10

typedef struct Process
{
    int process_id;
    char name[20];
    int arrival_time;
    int burst_time;
    int remaining_time;
} Process;

void round_robin(Process *processes, int num_processes)
{
    int current_time = 0;
    int i = 0;
    int completed = 0;

    while (!completed)
    {
        for (i = 0; i < num_processes; i++)
        {
            if (processes[i].remaining_time > 0 && processes[i].arrival_time <= current_time)
            {
                processes[i].remaining_time--;
                current_time++;

                if (processes[i].remaining_time == 0)
                {
                    completed = 1;
                    printf("Process %d completed.\n", processes[i].process_id);
                }
            }
        }

        current_time++;
    }
}

int main()
{
    Process processes[MAX_PROCESS];
    int num_processes = 0;

    // Create processes
    processes[num_processes].process_id = 1;
    strcpy(processes[num_processes].name, "Process A");
    processes[num_processes].arrival_time = 0;
    processes[num_processes].burst_time = 5;
    processes[num_processes].remaining_time = processes[num_processes].burst_time;
    num_processes++;

    processes[num_processes].process_id = 2;
    strcpy(processes[num_processes].name, "Process B");
    processes[num_processes].arrival_time = 2;
    processes[num_processes].burst_time = 4;
    processes[num_processes].remaining_time = processes[num_processes].burst_time;
    num_processes++;

    processes[num_processes].process_id = 3;
    strcpy(processes[num_processes].name, "Process C");
    processes[num_processes].arrival_time = 3;
    processes[num_processes].burst_time = 3;
    processes[num_processes].remaining_time = processes[num_processes].burst_time;
    num_processes++;

    round_robin(processes, num_processes);

    return 0;
}