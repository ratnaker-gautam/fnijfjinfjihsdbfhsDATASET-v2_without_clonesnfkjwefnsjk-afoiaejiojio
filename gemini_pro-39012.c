//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Data structure to represent a job
typedef struct Job {
    int id;
    int deadline;
    int profit;
} Job;

// Function to compare two jobs based on their deadlines
int compareJobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;

    return job1->deadline - job2->deadline;
}

// Function to find the maximum profit by scheduling jobs
int findMaxProfit(Job jobs[], int n) {
    // Sort the jobs based on their deadlines
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Initialize the profit and the number of slots
    int profit = 0;
    int slots[n];

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // Find the first available slot that can accommodate the current job
        int j = jobs[i].deadline - 1;
        while (j >= 0 && slots[j] != 0) {
            j--;
        }

        // If a slot is found, schedule the job and update the profit
        if (j >= 0) {
            slots[j] = 1;
            profit += jobs[i].profit;
        }
    }

    // Return the maximum profit
    return profit;
}

// Main function
int main() {
    // Initialize the jobs
    Job jobs[] = {{1, 2, 100}, {2, 1, 19}, {3, 2, 27}, {4, 1, 25}, {5, 3, 15}};
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the maximum profit by scheduling jobs
    int maxProfit = findMaxProfit(jobs, n);

    // Print the maximum profit
    printf("The maximum profit is %d\n", maxProfit);

    return 0;
}