//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// A job structure to represent a job with a start time, finish time, and profit.
typedef struct Job {
    int start;
    int finish;
    int profit;
} Job;

// A comparison function to sort jobs according to their finish times.
int compareJobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;

    return job1->finish - job2->finish;
}

// A recursive function to find the maximum profit from a set of jobs.
int maxProfit(Job jobs[], int n) {
    // If there are no jobs, return 0.
    if (n == 0) {
        return 0;
    }

    // Find the next job that can be scheduled.
    int nextJobIndex = -1;
    for (int i = 0; i < n; i++) {
        if (jobs[i].start >= jobs[n - 1].finish) {
            nextJobIndex = i;
            break;
        }
    }

    // If there is no next job, return the profit from the current job.
    if (nextJobIndex == -1) {
        return jobs[n - 1].profit;
    }

    // Recursively find the maximum profit from the remaining jobs.
    int maxProfitWithoutNextJob = maxProfit(jobs, n - 1);

    // Include the next job in the schedule.
    int profitWithNextJob = jobs[n - 1].profit + maxProfit(jobs, nextJobIndex);

    // Return the maximum of the two profits.
    return maxProfitWithoutNextJob > profitWithNextJob ? maxProfitWithoutNextJob : profitWithNextJob;
}

int main() {
    // Create a set of jobs.
    Job jobs[] = {
        {0, 6, 10},
        {1, 4, 20},
        {3, 5, 15},
        {5, 7, 18},
        {6, 9, 25}
    };

    // Sort the jobs according to their finish times.
    qsort(jobs, sizeof(jobs) / sizeof(Job), sizeof(Job), compareJobs);

    // Print the maximum profit from the set of jobs.
    printf("The maximum profit is: %d\n", maxProfit(jobs, sizeof(jobs) / sizeof(Job)));

    return 0;
}