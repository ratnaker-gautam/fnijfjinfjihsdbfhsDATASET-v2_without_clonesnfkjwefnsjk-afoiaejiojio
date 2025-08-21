//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void schedule()
{
    int i, j, quantum = 0, time_slice = 0, processes_completed = 0;
    int process_id[MAX], arrival_time[MAX], burst_time[MAX], remaining_time[MAX];
    char status[MAX] = "NEW";

    // Initialize the process parameters
    for (i = 0; i < MAX; i++)
    {
        process_id[i] = i + 1;
        arrival_time[i] = rand() % 10;
        burst_time[i] = rand() % 5 + 1;
        remaining_time[i] = burst_time[i];
    }

    // Calculate the time quantum
    quantum = rand() % 3 + 1;

    // Simulate the scheduling algorithm
    while (processes_completed < MAX)
    {
        time_slice++;

        // Find the process with the smallest remaining time
        for (i = 0; i < MAX; i++)
        {
            if (status[i] == "RUNNING" && remaining_time[i] < remaining_time[j])
            {
                j = i;
            }
        }

        // If the process has completed, update its status and calculate the time it spent waiting
        if (remaining_time[j] == 0)
        {
            status[j] = "COMPLETE";
            processes_completed++;
            printf("Process %d completed.\n", process_id[j]);
        }

        // Subtract the time quantum from the remaining time of the process
        remaining_time[j] -= quantum;

        // If the time quantum is not completed, update the process's status to "RUNNING"
        if (remaining_time[j] > 0)
        {
            status[j] = "RUNNING";
        }
    }

    // Print the results
    printf("Total time elapsed: %d\n", time_slice);
    printf("Number of processes completed: %d\n", processes_completed);
}

int main()
{
    schedule();

    return 0;
}