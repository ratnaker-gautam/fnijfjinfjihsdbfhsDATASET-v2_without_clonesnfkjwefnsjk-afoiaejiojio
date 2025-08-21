//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void cpu_scheduling(int process_no, int quantum, int *ready_queue)
{
    int time_quantum = quantum;
    int i;

    // Simulate process execution
    for (i = 0; i < time_quantum; i++)
    {
        printf("Process %d is executing...\n", process_no);
    }

    // Check if the process has completed
    if (time_quantum == 0)
    {
        printf("Process %d has completed.\n", process_no);
        ready_queue[process_no] = 0;
    }
    else
    {
        // Move the process to the ready queue
        ready_queue[process_no] = 1;

        // Schedule the next process
        cpu_scheduling(ready_queue[process_no], time_quantum, ready_queue);
    }
}

int main()
{
    int processes = 5;
    int quantum = 3;
    int ready_queue[processes];

    // Initialize the ready queue
    for (int i = 0; i < processes; i++)
    {
        ready_queue[i] = 0;
    }

    // Simulate process arrival
    ready_queue[0] = 1;
    ready_queue[2] = 1;

    // Start the CPU scheduler
    cpu_scheduling(0, quantum, ready_queue);

    return 0;
}