//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Data structure to represent a job
typedef struct Job {
    int start; // Start time of the job
    int finish; // Finish time of the job
    int profit; // Profit of the job
} Job;

// Function to compare jobs based on their finish time
int compareJobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->finish - job2->finish;
}

// Function to find the latest non-overlapping job
int findLatestNonOverlappingJob(Job jobs[], int n, int i) {
    // Iterate through the jobs in reverse order
    for (int j = i - 1; j >= 0; j--) {
        // If the current job's finish time is less than or equal to the start time of the ith job, then it is a non-overlapping job
        if (jobs[j].finish <= jobs[i].start) {
            return j;
        }
    }

    // If no non-overlapping job is found, return -1
    return -1;
}

// Function to find the maximum profit from a set of jobs
int maxProfit(Job jobs[], int n) {
    // Sort the jobs based on their finish time
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Initialize the maximum profit to 0
    int max_profit = 0;

    // Iterate through the jobs
    for (int i = 0; i < n; i++) {
        // Find the latest non-overlapping job
        int j = findLatestNonOverlappingJob(jobs, n, i);

        // If a non-overlapping job is found, update the maximum profit
        if (j != -1) {
            max_profit += jobs[i].profit;
        }
    }

    // Return the maximum profit
    return max_profit;
}

// Driver code
int main() {
    // Create an array of jobs
    Job jobs[] = {
        {1, 2, 50},
        {3, 5, 20},
        {6, 19, 100},
        {2, 10, 25},
        {1, 9, 30}
    };
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the maximum profit from the set of jobs
    int max_profit = maxProfit(jobs, n);

    // Print the maximum profit
    printf("The maximum profit is: %d\n", max_profit);

    return 0;
}