//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Custom data structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;       // Deadline of the job
    int profit;         // Profit associated with completing the job
} Job;

// Function to compare two jobs based on their deadlines
int compare_jobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->deadline - job2->deadline;
}

// Function to find the maximum number of jobs that can be completed by a given deadline
int find_max_jobs(Job *jobs, int n, int deadline) {
    // Sort the jobs by their deadlines in ascending order
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize the count of jobs completed to 0
    int jobs_completed = 0;

    // Initialize the current time to 0
    int current_time = 0;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // If the current time is less than or equal to the deadline of the job
        if (current_time <= jobs[i].deadline) {
            // Increment the count of jobs completed
            jobs_completed++;

            // Update the current time
            current_time += jobs[i].profit;
        }
    }

    // Return the count of jobs completed
    return jobs_completed;
}

int main() {
    // Initialize the number of jobs
    int n = 5;

    // Initialize the array of jobs
    Job jobs[] = {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15}
    };

    // Initialize the deadline
    int deadline = 2;

    // Find the maximum number of jobs that can be completed by the given deadline
    int max_jobs = find_max_jobs(jobs, n, deadline);

    // Print the maximum number of jobs
    printf("The maximum number of jobs that can be completed by the given deadline is: %d\n", max_jobs);

    return 0;
}