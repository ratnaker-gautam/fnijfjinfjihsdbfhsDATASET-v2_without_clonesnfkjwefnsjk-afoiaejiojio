//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a job
typedef struct Job {
    char id[10];     // Job ID
    int deadline;    // Deadline of the job
    int profit;      // Profit of the job
} Job;

// Comparison function for sorting jobs by decreasing profit
int compare_by_profit(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;

    return job2->profit - job1->profit;
}

// Function to schedule jobs greedily
void schedule_jobs(Job jobs[], int n) {
    // Sort jobs by decreasing profit
    qsort(jobs, n, sizeof(Job), compare_by_profit);

    // Initialize the schedule to empty
    int schedule[n];
    memset(schedule, 0, sizeof(schedule));

    // Iterate over jobs and schedule them in the earliest available slot
    for (int i = 0; i < n; i++) {
        // Find the earliest available slot for the job
        int slot = jobs[i].deadline;
        while (slot >= 0 && schedule[slot] != 0) {
            slot--;
        }

        // If a slot is found, schedule the job
        if (slot >= 0) {
            schedule[slot] = i + 1;
        }
    }

    // Print the scheduled jobs
    printf("Scheduled jobs:\n");
    for (int i = 0; i < n; i++) {
        if (schedule[i] != 0) {
            printf("%s ", jobs[schedule[i] - 1].id);
        }
    }
    printf("\n");
}

int main() {
    // Initialize jobs
    Job jobs[] = {
        {"J1", 2, 6},
        {"J2", 1, 4},
        {"J3", 3, 5},
        {"J4", 4, 7},
        {"J5", 5, 2}
    };

    int n = sizeof(jobs) / sizeof(Job);

    // Schedule jobs
    schedule_jobs(jobs, n);

    return 0;
}