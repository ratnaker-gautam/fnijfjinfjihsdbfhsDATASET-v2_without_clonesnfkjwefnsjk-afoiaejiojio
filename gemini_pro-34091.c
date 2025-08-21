//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A job with a start time, end time, and profit
typedef struct Job {
    int start;
    int end;
    int profit;
} Job;

// Comparator function for sorting jobs by end time
int compare_jobs(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;
    return job1->end - job2->end;
}

// Function to find the maximum profit from a set of jobs
int find_max_profit(Job jobs[], int n) {
    // Sort jobs by end time
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize the maximum profit and the current time
    int max_profit = 0;
    int current_time = 0;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // If the current time is greater than or equal to the start time of the job, then we can take the job
        if (current_time >= jobs[i].start) {
            // Update the maximum profit and the current time
            max_profit += jobs[i].profit;
            current_time = jobs[i].end;
        }
    }

    // Return the maximum profit
    return max_profit;
}

// Driver code
int main() {
    // Create a set of jobs
    Job jobs[] = {
        {0, 6, 5},
        {1, 4, 2},
        {3, 5, 3},
        {4, 7, 4},
        {5, 8, 1}
    };
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the maximum profit
    int max_profit = find_max_profit(jobs, n);

    // Print the maximum profit
    printf("The maximum profit is %d\n", max_profit);

    return 0;
}