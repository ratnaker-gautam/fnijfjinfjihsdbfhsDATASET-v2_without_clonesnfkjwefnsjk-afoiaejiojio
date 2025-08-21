//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Data structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;       // Deadline of the job
    int profit;         // Profit associated with the job
} Job;

// Comparison function to sort jobs based on their deadlines
int compare_jobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->deadline - job2->deadline;
}

// Function to schedule jobs using a greedy algorithm
void schedule_jobs(Job jobs[], int n) {
    // Sort jobs based on their deadlines
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize the scheduled jobs array
    int scheduled_jobs[n];
    for (int i = 0; i < n; i++) {
        scheduled_jobs[i] = -1;
    }

    // Initialize the profit
    int profit = 0;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // Find the latest available slot for the current job
        int slot = jobs[i].deadline - 1;
        while (slot >= 0 && scheduled_jobs[slot] != -1) {
            slot--;
        }

        // If a slot is available, schedule the job and update the profit
        if (slot >= 0) {
            scheduled_jobs[slot] = jobs[i].id;
            profit += jobs[i].profit;
        }
    }

    // Print the scheduled jobs and the profit
    printf("Scheduled jobs:\n");
    for (int i = 0; i < n; i++) {
        if (scheduled_jobs[i] != -1) {
            printf("%d ", scheduled_jobs[i]);
        }
    }
    printf("\n");
    printf("Total profit: %d\n", profit);
}

// Main function
int main() {
    // Create an array of jobs
    Job jobs[] = {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15},
    };

    // Number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs
    schedule_jobs(jobs, n);

    return 0;
}