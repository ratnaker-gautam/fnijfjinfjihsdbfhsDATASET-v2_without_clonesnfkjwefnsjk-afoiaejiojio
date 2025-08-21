//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Custom data structure to represent a job
typedef struct Job {
    int id;
    int deadline;
    int profit;
} Job;

// Function to compare jobs based on their deadlines
int compareJobs(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;
    return job1->deadline - job2->deadline;
}

// Function to schedule jobs using a greedy algorithm
int jobScheduling(Job jobs[], int n) {
    // Sort jobs in non-decreasing order of deadlines
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Initialize the schedule with all slots empty
    int schedule[n];
    for (int i = 0; i < n; i++) {
        schedule[i] = -1;
    }

    // Iterate over the jobs in sorted order
    int max_profit = 0;
    for (int i = 0; i < n; i++) {
        // Find the latest available slot for the current job
        int latest_slot = -1;
        for (int j = jobs[i].deadline - 1; j >= 0; j--) {
            if (schedule[j] == -1) {
                latest_slot = j;
                break;
            }
        }

        // If a slot is available, schedule the job
        if (latest_slot != -1) {
            schedule[latest_slot] = jobs[i].id;
            max_profit += jobs[i].profit;
        }
    }

    // Print the scheduled jobs and the maximum profit
    printf("Scheduled Jobs:\n");
    for (int i = 0; i < n; i++) {
        if (schedule[i] != -1) {
            printf("%d ", schedule[i]);
        }
    }
    printf("\nMaximum Profit: %d\n", max_profit);

    return max_profit;
}

int main() {
    // Example set of jobs
    Job jobs[] = {
        {1, 2, 50},
        {2, 1, 10},
        {3, 2, 20},
        {4, 1, 30},
        {5, 3, 15}
    };

    // Number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule jobs and print the maximum profit
    jobScheduling(jobs, n);

    return 0;
}