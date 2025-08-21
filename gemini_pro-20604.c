//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a job
typedef struct job {
    int id;             // Job ID
    int arrival_time;   // Arrival time
    int burst_time;     // Burst time
} job;

// Function to compare jobs by arrival time
int compare_arrival_time(const void *a, const void *b) {
    const job *j1 = (const job *)a;
    const job *j2 = (const job *)b;

    return j1->arrival_time - j2->arrival_time;
}

// Function to compare jobs by burst time
int compare_burst_time(const void *a, const void *b) {
    const job *j1 = (const job *)a;
    const job *j2 = (const job *)b;

    return j1->burst_time - j2->burst_time;
}

// Function to find the minimum time required to complete all jobs
int find_min_completion_time(job *jobs, int n) {
    // Sort the jobs by arrival time
    qsort(jobs, n, sizeof(job), compare_arrival_time);

    // Initialize the current time to 0
    int current_time = 0;

    // Initialize the total completion time to 0
    int total_completion_time = 0;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // If the current time is less than the arrival time of the job, then wait until the arrival time
        if (current_time < jobs[i].arrival_time) {
            current_time = jobs[i].arrival_time;
        }

        // Add the burst time of the job to the current time
        current_time += jobs[i].burst_time;

        // Add the completion time of the job to the total completion time
        total_completion_time += current_time - jobs[i].arrival_time;
    }

    // Return the total completion time
    return total_completion_time;
}

// Main function
int main() {
    // Define an array of jobs
    job jobs[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 1},
        {4, 6, 2},
        {5, 8, 4}
    };

    // Get the number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the minimum time required to complete all jobs
    int min_completion_time = find_min_completion_time(jobs, n);

    // Print the minimum time required to complete all jobs
    printf("Minimum time required to complete all jobs: %d\n", min_completion_time);

    return 0;
}