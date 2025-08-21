//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// A job has a start time, finish time, and profit.
struct Job {
    int start;
    int finish;
    int profit;
};

// Compare two jobs based on their finish times.
int compareJobs(const void *a, const void *b) {
    const struct Job *job1 = (const struct Job *)a;
    const struct Job *job2 = (const struct Job *)b;
    return job1->finish - job2->finish;
}

// Find the maximum profit from a set of jobs.
int findMaxProfit(struct Job jobs[], int n) {
    // Sort the jobs based on their finish times.
    qsort(jobs, n, sizeof(struct Job), compareJobs);

    // Initialize the maximum profit to 0.
    int maxProfit = 0;

    // Initialize the current profit to 0.
    int currentProfit = 0;

    // Iterate over the jobs.
    for (int i = 0; i < n; i++) {
        // If the current job does not overlap with any of the previous jobs,
        // then add its profit to the current profit.
        if (jobs[i].start >= currentProfit) {
            currentProfit += jobs[i].profit;

            // Update the maximum profit.
            if (currentProfit > maxProfit) {
                maxProfit = currentProfit;
            }
        }
    }

    // Return the maximum profit.
    return maxProfit;
}

// Test the findMaxProfit function.
int main() {
    // Create a set of jobs.
    struct Job jobs[] = {
        {0, 6, 10},
        {2, 5, 15},
        {4, 7, 20},
        {6, 8, 25},
        {8, 10, 30}
    };

    // Find the maximum profit from the set of jobs.
    int maxProfit = findMaxProfit(jobs, sizeof(jobs) / sizeof(struct Job));

    // Print the maximum profit.
    printf("The maximum profit is %d.\n", maxProfit);

    return 0;
}