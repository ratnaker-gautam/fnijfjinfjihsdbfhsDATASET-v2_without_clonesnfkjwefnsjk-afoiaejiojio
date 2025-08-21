//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;       // Deadline of the job
    int profit;         // Profit of the job
} Job;

// Function to compare jobs based on their profit
int compare(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job2->profit - job1->profit;
}

// Function to schedule jobs using greedy algorithm
void scheduleJobs(Job jobs[], int n) {
    // Sort jobs in decreasing order of profit
    qsort(jobs, n, sizeof(Job), compare);

    // Initialize a boolean array to store whether a slot is filled or not
    int slots[n];
    for (int i = 0; i < n; i++) {
        slots[i] = 0;
    }

    // Iterate over jobs in decreasing order of profit
    for (int i = 0; i < n; i++) {
        // Find the first available slot for the current job
        for (int j = jobs[i].deadline - 1; j >= 0; j--) {
            if (slots[j] == 0) {
                slots[j] = 1;
                printf("Scheduled job %d for slot %d\n", jobs[i].id, j + 1);
                break;
            }
        }
    }
}

// Main function
int main() {
    // Create an array of jobs
    Job jobs[] = {
        {1, 4, 20},
        {2, 1, 10},
        {3, 1, 40},
        {4, 1, 30},
        {5, 2, 10}
    };

    // Number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule jobs using greedy algorithm
    scheduleJobs(jobs, n);

    return 0;
}