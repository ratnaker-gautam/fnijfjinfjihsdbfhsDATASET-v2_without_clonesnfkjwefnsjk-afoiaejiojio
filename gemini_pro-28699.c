//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// A job structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;       // Deadline of the job
    int profit;         // Profit associated with the job
} Job;

// A function to compare two jobs based on their profit
int compareJobs(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;
    return (job2->profit - job1->profit);
}

// A function to print the jobs in the order they should be scheduled
void printJobs(Job jobs[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Job ID: %d, Deadline: %d, Profit: %d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);
    }
}

// A function to schedule the jobs in the order they should be scheduled
void scheduleJobs(Job jobs[], int n) {
    // Sort the jobs based on their profit in descending order
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Create an array to store the scheduled jobs
    Job scheduledJobs[n];

    // Initialize the scheduledJobs array
    for (int i = 0; i < n; i++) {
        scheduledJobs[i].id = -1;
        scheduledJobs[i].deadline = -1;
        scheduledJobs[i].profit = -1;
    }

    // Initialize the current deadline and profit
    int currentDeadline = 0;
    int currentProfit = 0;

    // Iterate over the jobs in sorted order
    for (int i = 0; i < n; i++) {
        // If the current deadline is less than the job's deadline
        if (currentDeadline < jobs[i].deadline) {
            // Schedule the job
            scheduledJobs[currentDeadline] = jobs[i];

            // Update the current deadline and profit
            currentDeadline++;
            currentProfit += jobs[i].profit;
        }
    }

    // Print the scheduled jobs
    printJobs(scheduledJobs, n);
}

// A test function to test the scheduleJobs() function
int main() {
    // Create an array of jobs
    Job jobs[] = {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15},
    };

    // Get the number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs
    scheduleJobs(jobs, n);

    return 0;
}