//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

void schedule()
{
    int i, j, quantum = 0, total_time = 0, completed = 0;
    int process_id[MAX], arrival_time[MAX], burst_time[MAX];
    float waiting_time[MAX], turnaround_time[MAX];

    for (i = 0; i < MAX; i++)
    {
        process_id[i] = i + 1;
        arrival_time[i] = rand() % 10;
        burst_time[i] = rand() % 5;
    }

    while (completed < MAX)
    {
        for (i = 0; i < MAX; i++)
        {
            if (arrival_time[i] <= quantum && burst_time[i] > 0)
            {
                burst_time[i]--;
                quantum++;
                if (burst_time[i] == 0)
                {
                    completed++;
                    waiting_time[i] = quantum - arrival_time[i];
                    turnaround_time[i] = waiting_time[i] + arrival_time[i];
                }
            }
        }

        quantum = 0;
    }

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < MAX; i++)
    {
        printf("%d\t%d\t%d\t%f\t%f\n", process_id[i], arrival_time[i], burst_time[i], waiting_time[i], turnaround_time[i]);
    }

    printf("\nTotal Time: %d", total_time);
}

int main()
{
    schedule();

    return 0;
}