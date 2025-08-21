//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Structure to represent a job
typedef struct Job
{
    int arrivalTime;    // Arrival time of the job
    int processingTime;  // Processing time of the job
    int priority;        // Priority of the job
} Job;

// Function to compare jobs based on their priorities
int jobComparator(const void *a, const void *b)
{
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;

    return job1->priority - job2->priority;
}

// Function to find the minimum time required to complete all jobs
int minCompletionTime(Job jobs[], int n)
{
    // Sort jobs based on their priorities in ascending order
    qsort(jobs, n, sizeof(Job), jobComparator);

    // Initialize the minimum time required to complete all jobs
    int minTime = 0;

    // Keep track of the current time and the number of jobs completed
    int currentTime = 0, completedJobs = 0;

    // Iterate through the sorted jobs
    for (int i = 0; i < n; i++)
    {
        // If the current time is less than the arrival time of the job,
        // wait until the job arrives
        if (currentTime < jobs[i].arrivalTime)
        {
            currentTime = jobs[i].arrivalTime;
        }

        // Increment the current time by the processing time of the job
        currentTime += jobs[i].processingTime;

        // Increment the number of completed jobs
        completedJobs++;

        // If all jobs are completed, break out of the loop
        if (completedJobs == n)
        {
            break;
        }
    }

    // Return the minimum time required to complete all jobs
    return minTime;
}

// Driver code to test the minCompletionTime function
int main()
{
    // Create an array of jobs
    Job jobs[] = {
        {0, 4, 2},
        {2, 5, 1},
        {4, 3, 3},
        {6, 2, 4},
        {8, 1, 5},
    };

    // Get the number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the minimum time required to complete all jobs
    int minTime = minCompletionTime(jobs, n);

    // Print the minimum time required to complete all jobs
    printf("The minimum time required to complete all jobs is: %d\n", minTime);

    return 0;
}