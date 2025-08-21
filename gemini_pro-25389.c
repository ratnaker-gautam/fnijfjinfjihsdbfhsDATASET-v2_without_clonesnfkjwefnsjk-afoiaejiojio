//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;       // Deadline of the job
    int profit;         // Profit associated with the job
} Job;

// Comparison function to sort jobs according to their profit in descending order
int compare_jobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job2->profit - job1->profit;
}

// Function to schedule jobs using greedy algorithm
void schedule_jobs(Job jobs[], int n) {
    // Sort the jobs in decreasing order of profit
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize an array to track the availability of time slots
    int time_slots[n];
    for (int i = 0; i < n; i++) {
        time_slots[i] = 0;
    }

    // Schedule the jobs one by one
    int total_profit = 0;
    for (int i = 0; i < n; i++) {
        // Find the first available time slot for the current job
        int j;
        for (j = jobs[i].deadline - 1; j >= 0; j--) {
            if (time_slots[j] == 0) {
                break;
            }
        }

        // If a time slot is found, schedule the job and update the total profit
        if (j >= 0) {
            time_slots[j] = 1;
            total_profit += jobs[i].profit;
        }
    }

    // Print the scheduled jobs
    printf("Scheduled Jobs:\n");
    for (int i = 0; i < n; i++) {
        if (time_slots[jobs[i].deadline - 1] == 1) {
            printf("Job %d with profit %d\n", jobs[i].id, jobs[i].profit);
        }
    }

    // Print the total profit earned
    printf("Total profit earned: %d\n", total_profit);
}

// Main function
int main() {
    // Initialize an array of jobs
    Job jobs[] = {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15},
    };

    // Number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs using greedy algorithm
    schedule_jobs(jobs, n);

    return 0;
}