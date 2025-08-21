//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Structure to represent a job
typedef struct Job {
    int id; // Job ID
    int deadline; // Deadline of the job
    int profit; // Profit associated with the job
} Job;

// Function to compare jobs based on their deadlines
int compareJobs(const void* a, const void* b) {
    const Job* job1 = (const Job*)a;
    const Job* job2 = (const Job*)b;
    return job2->deadline - job1->deadline;
}

// Function to schedule jobs using greedy algorithm
void scheduleJobs(Job jobs[], int n) {
    // Sort jobs in decreasing order of their deadlines
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Initialize the time slot to 0
    int time = 0;

    // Initialize the profit to 0
    int profit = 0;

    // Iterate through the sorted jobs
    for (int i = 0; i < n; i++) {
        // If the current time slot is available
        if (jobs[i].deadline >= time) {
            // Schedule the current job
            time++;
            profit += jobs[i].profit;
        }
    }

    // Print the maximum profit
    printf("Maximum profit: %d\n", profit);
}

// Driver code
int main() {
    // Create an array of jobs
    Job jobs[] = {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15}
    };

    // Get the number of jobs
    int n = sizeof(jobs) / sizeof(Job);

    // Schedule the jobs
    scheduleJobs(jobs, n);

    return 0;
}