//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// A job structure to represent a job with a start time, finish time and profit
typedef struct Job
{
    int start;
    int finish;
    int profit;
} Job;

// A function to compare two jobs based on their finish times
int compareJobs(const void *a, const void *b)
{
    Job *j1 = (Job *)a;
    Job *j2 = (Job *)b;
    return j1->finish - j2->finish;
}

// A function to find the maximum profit by scheduling jobs greedily
int scheduleJobs(Job jobs[], int n)
{
    // Sort the jobs based on their finish times
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Initialize the maximum profit
    int maxProfit = 0;

    // Initialize the current time to 0
    int currentTime = 0;

    // Iterate over the jobs and schedule them greedily
    for (int i = 0; i < n; i++)
    {
        // If the current time is less than the start time of the current job, then wait until the start time
        if (currentTime < jobs[i].start)
        {
            currentTime = jobs[i].start;
        }

        // If the current time is greater than or equal to the start time of the current job, then schedule the current job
        if (currentTime >= jobs[i].start)
        {
            // Update the current time to the finish time of the current job
            currentTime = jobs[i].finish;

            // Update the maximum profit by adding the profit of the current job
            maxProfit += jobs[i].profit;
        }
    }

    // Return the maximum profit
    return maxProfit;
}

// A function to print the jobs
void printJobs(Job jobs[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("Job %d: start = %d, finish = %d, profit = %d\n", i + 1, jobs[i].start, jobs[i].finish, jobs[i].profit);
    }
}

// A main function to test the scheduleJobs function
int main()
{
    // Create an array of jobs
    Job jobs[] = {{1, 2, 50}, {3, 5, 20}, {6, 19, 100}, {2, 10, 25}, {1, 9, 30}};

    // Get the number of jobs
    int n = sizeof(jobs) / sizeof(Job);

    // Print the jobs
    printf("Jobs:\n");
    printJobs(jobs, n);

    // Schedule the jobs greedily
    int maxProfit = scheduleJobs(jobs, n);

    // Print the maximum profit
    printf("Maximum profit: %d\n", maxProfit);

    return 0;
}