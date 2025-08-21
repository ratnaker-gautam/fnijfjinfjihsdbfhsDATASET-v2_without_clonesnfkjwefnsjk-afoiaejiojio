//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to represent a job
typedef struct Job {
    int id;
    int deadline;
    int profit;
} Job;

// Function to compare jobs based on their deadlines
int compare_jobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->deadline - job2->deadline;
}

// Function to schedule jobs using Greedy Algorithm
void schedule_jobs(Job jobs[], int n) {
    // Sort jobs based on their deadlines
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize a boolean array to store whether a slot is available
    bool slots[n];
    for (int i = 0; i < n; i++) {
        slots[i] = false;
    }

    // Schedule jobs in the available slots
    int max_profit = 0;
    for (int i = 0; i < n; i++) {
        for (int j = jobs[i].deadline - 1; j >= 0; j--) {
            if (!slots[j]) {
                slots[j] = true;
                max_profit += jobs[i].profit;
                break;
            }
        }
    }

    // Print the scheduled jobs and their profits
    printf("Scheduled Jobs:\n");
    for (int i = 0; i < n; i++) {
        if (slots[i]) {
            printf("Job %d: Deadline %d, Profit %d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);
        }
    }

    printf("Maximum Profit: %d\n", max_profit);
}

// Main function
int main() {
    // Initialize jobs
    Job jobs[] = {
        {1, 4, 20},
        {2, 1, 10},
        {3, 1, 40},
        {4, 1, 30},
        {5, 2, 10}
    };

    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule jobs
    schedule_jobs(jobs, n);

    return 0;
}