//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;     // Deadline of the job
    int profit;        // Profit of the job
} Job;

// Function to compare two jobs based on their deadlines
int compare(const void *a, const void *b) {
    const Job *j1 = (const Job *)a;
    const Job *j2 = (const Job *)b;
    return j1->deadline - j2->deadline;
}

// Function to find the maximum profit by scheduling jobs
int findMaxProfit(Job jobs[], int n) {
    // Sort the jobs based on their deadlines
    qsort(jobs, n, sizeof(Job), compare);

    // Initialize the profit and the time slot
    int profit = 0;
    int time = 0;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // If the job can be scheduled in the current time slot
        if (time + jobs[i].id <= jobs[i].deadline) {
            // Schedule the job
            profit += jobs[i].profit;
            time += jobs[i].id;
        }
    }

    // Return the maximum profit
    return profit;
}

// Main function
int main() {
    // Create an array of jobs
    Job jobs[] = {{1, 2, 100}, {2, 1, 19}, {3, 2, 27}, {4, 1, 25}, {5, 3, 15}};

    // Get the number of jobs
    int n = sizeof(jobs) / sizeof(Job);

    // Find the maximum profit
    int profit = findMaxProfit(jobs, n);

    // Print the maximum profit
    printf("The maximum profit is %d\n", profit);

    return 0;
}