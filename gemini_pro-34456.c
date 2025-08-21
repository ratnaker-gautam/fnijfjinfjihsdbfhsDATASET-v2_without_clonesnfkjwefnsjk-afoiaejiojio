//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Creating a custom data type to store job details
typedef struct Job {
    int job_id;
    int profit;
    int deadline;
} Job;

// Function to compare two jobs based on their profit
int compareProfit(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;
    return job2->profit - job1->profit;
}

// Function to find the maximum profit
int findMaxProfit(Job jobs[], int n) {
    // Sort the jobs based on their profit in descending order
    qsort(jobs, n, sizeof(Job), compareProfit);

    int max_deadline = 0;
    // Find the maximum deadline
    for (int i = 0; i < n; i++) {
        if (jobs[i].deadline > max_deadline) {
            max_deadline = jobs[i].deadline;
        }
    }

    // Create an array to store the selected jobs
    int selected_jobs[max_deadline];
    for (int i = 0; i < max_deadline; i++) {
        selected_jobs[i] = -1;
    }

    // Initialize the maximum profit to zero
    int max_profit = 0;

    // Iterate through the jobs
    for (int i = 0; i < n; i++) {
        // Find the latest available slot for the job
        int latest_available_slot = jobs[i].deadline - 1;

        // Check if the job can be selected
        while (latest_available_slot >= 0 && selected_jobs[latest_available_slot] != -1) {
            latest_available_slot--;
        }

        // If a slot is available, select the job and update the maximum profit
        if (latest_available_slot >= 0) {
            selected_jobs[latest_available_slot] = jobs[i].job_id;
            max_profit += jobs[i].profit;
        }
    }

    // Return the maximum profit
    return max_profit;
}

int main() {
    // Initialize the array of jobs
    Job jobs[] = {
        {1, 20, 1},
        {2, 15, 2},
        {3, 10, 2},
        {4, 5, 1},
        {5, 1, 3},
    };

    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the maximum profit
    int max_profit = findMaxProfit(jobs, n);

    // Print the maximum profit
    printf("Maximum Profit: %d\n", max_profit);

    return 0;
}