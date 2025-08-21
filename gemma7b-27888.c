//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

void schedule()
{
    int i, j, time = 0, quantum = 3, ready_queue[MAX], process_queue[MAX], completed_queue[MAX];

    for (i = 0; i < MAX; i++)
    {
        ready_queue[i] = 0;
        process_queue[i] = 0;
        completed_queue[i] = 0;
    }

    // Simulate process arrival
    process_queue[0] = 5;
    process_queue[1] = 8;
    process_queue[2] = 2;
    process_queue[3] = 4;
    process_queue[4] = 6;

    // Round robin scheduling
    while (!completed_queue[MAX - 1])
    {
        for (i = 0; i < MAX; i++)
        {
            if (ready_queue[i] && time % quantum == 0)
            {
                ready_queue[i] = 0;
                time = process_queue[i];
                completed_queue[i] = 1;
            }
        }

        time++;
    }

    // Print completion order
    for (i = 0; i < MAX; i++)
    {
        printf("Process %d completed at time %d\n", process_queue[i], completed_queue[i]);
    }
}

int main()
{
    schedule();

    return 0;
}