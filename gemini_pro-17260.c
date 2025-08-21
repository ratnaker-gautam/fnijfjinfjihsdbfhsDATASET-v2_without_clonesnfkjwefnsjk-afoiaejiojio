//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// A job has a start time, finish time, and profit.
typedef struct Job {
    int start;
    int finish;
    int profit;
} Job;

// Compare jobs by finish time.
int compareJobs(const void* a, const void* b) {
    const Job* job1 = (const Job*) a;
    const Job* job2 = (const Job*) b;
    return job1->finish - job2->finish;
}

// Find the maximum profit subset of jobs.
int maxProfitSubset(Job jobs[], int n) {
    // Sort jobs by finish time.
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Initialize dp array.
    int dp[n];
    dp[0] = jobs[0].profit;
    for (int i = 1; i < n; i++) {
        dp[i] = jobs[i].profit;

        // Find the maximum profit subset that ends before job i.
        for (int j = i - 1; j >= 0; j--) {
            if (jobs[j].finish <= jobs[i].start) {
                dp[i] = fmax(dp[i], dp[j] + jobs[i].profit);
            }
        }
    }

    // Return the maximum profit.
    int maxProfit = 0;
    for (int i = 0; i < n; i++) {
        maxProfit = fmax(maxProfit, dp[i]);
    }
    return maxProfit;
}

// Test the maxProfitSubset function.
int main() {
    Job jobs[] = {{1, 2, 50}, {3, 5, 20}, {6, 19, 100}, {2, 100, 200}};
    int n = sizeof(jobs) / sizeof(jobs[0]);
    int maxProfit = maxProfitSubset(jobs, n);
    printf("The maximum profit is %d\n", maxProfit);
    return 0;
}