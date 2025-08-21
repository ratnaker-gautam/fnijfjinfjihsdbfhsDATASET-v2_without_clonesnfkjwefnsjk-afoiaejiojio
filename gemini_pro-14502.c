//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Structure to represent a job
typedef struct job {
    int start;
    int end;
    int profit;
} job;

// Function to compare jobs based on their finish time
int compare(const void *a, const void *b) {
    const job *job1 = a;
    const job *job2 = b;
    return job1->end - job2->end;
}

// Function to find the maximum profit using Greedy Algorithm
int max_profit(job jobs[], int n) {
    // Sort jobs based on their finish time
    qsort(jobs, n, sizeof(job), compare);

    // Initialize the profit
    int profit = 0;

    // Initialize the current time
    int current_time = 0;

    // Iterate over all jobs
    for (int i = 0; i < n; i++) {
        // If the current time is greater than or equal to the start time of the job, then the job can be scheduled
        if (current_time >= jobs[i].start) {
            // Update the current time
            current_time = jobs[i].end;

            // Add the profit of the job to the total profit
            profit += jobs[i].profit;
        }
    }

    // Return the maximum profit
    return profit;
}

// Driver code to test the above function
int main() {
    // Initialize the jobs
    job jobs[] = { {1, 2, 50}, {3, 5, 20}, {6, 19, 100}, {2, 100, 200} };

    // Number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the maximum profit
    int profit = max_profit(jobs, n);

    // Print the maximum profit
    printf("Maximum profit: %d\n", profit);

    return 0;
}