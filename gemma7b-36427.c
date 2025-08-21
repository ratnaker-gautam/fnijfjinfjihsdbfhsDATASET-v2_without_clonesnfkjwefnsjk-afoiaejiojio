//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void schedule()
{
    int i, j, k, quantum, process_quantum, available, current_process = -1, completed = 0;
    int process_list[MAX] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int ready_queue[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int completed_queue[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    quantum = 2;
    process_quantum = 3;
    available = MAX;

    for (i = 0; i < MAX; i++)
    {
        if (process_list[i] != 0)
        {
            ready_queue[i] = 1;
        }
    }

    while (!completed)
    {
        for (j = 0; j < MAX; j++)
        {
            if (ready_queue[j] && current_process == -1)
            {
                current_process = j;
            }
        }

        if (current_process != -1)
        {
            for (k = 0; k < process_quantum; k++)
            {
                completed_queue[current_process] = 1;
                available++;
            }

            current_process = -1;
        }
    }

    printf("Process Scheduling Simulation:\n");
    for (i = 0; i < MAX; i++)
    {
        printf("Process %d:", process_list[i]);
        if (completed_queue[i] == 1)
        {
            printf(" (Completed)\n");
        }
        else
        {
            printf(" (Ready)\n");
        }
    }

    printf("\nTotal Processes Completed: %d\n", completed);
}

int main()
{
    schedule();

    return 0;
}