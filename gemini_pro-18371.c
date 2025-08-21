//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// A Job structure represents a task which
// needs to be finished
typedef struct Job
{
    int id; // Job Id
    int deadline; // Deadline of the job
    int profit; // Profit if the job is finished
} Job;

// A function to compare two jobs based on their
// profit
int compare(const void *a, const void *b)
{
    const Job *a1 = (const Job *)a;
    const Job *b1 = (const Job *)b;
    return b1->profit - a1->profit;
}

// A function to print the jobs in order
// of their completion
void printJobScheduling(Job arr[], int n)
{
    // Sort the jobs in decreasing order of profit
    qsort(arr, n, sizeof(Job), compare);

    // Create a vector to store the jobs that
    // are scheduled
    int scheduled[n];

    // Initialize the vector with -1
    for (int i = 0; i < n; i++)
    {
        scheduled[i] = -1;
    }

    // Iterate over the jobs
    for (int i = 0; i < n; i++)
    {
        // Find the earliest available slot
        for (int j = arr[i].deadline - 1; j >= 0; j--)
        {
            if (scheduled[j] == -1)
            {
                scheduled[j] = arr[i].id;
                break;
            }
        }
    }

    // Print the scheduled jobs
    for (int i = 0; i < n; i++)
    {
        if (scheduled[i] != -1)
        {
            printf("%d ", scheduled[i]);
        }
    }

    printf("\n");
}

// Driver code to test the above functions
int main()
{
    Job arr[] = {{1, 2, 100}, {2, 1, 19}, {3, 2, 27},
                  {4, 1, 25}, {5, 3, 15}};
    int n = sizeof(arr) / sizeof(arr[0]);

    printJobScheduling(arr, n);

    return 0;
}