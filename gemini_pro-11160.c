//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to represent a job
typedef struct Job {
    int arrival_time;
    int burst_time;
    int priority;
    bool completed;
} Job;

// Function to compare jobs based on their priority
int compare_jobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;

    return job1->priority - job2->priority;
}

// Function to find the minimum arrival time among a set of jobs
int find_min_arrival_time(Job *jobs, int n) {
    int min_arrival_time = jobs[0].arrival_time;

    for (int i = 1; i < n; i++) {
        if (jobs[i].arrival_time < min_arrival_time) {
            min_arrival_time = jobs[i].arrival_time;
        }
    }

    return min_arrival_time;
}

// Function to schedule jobs using the priority scheduling algorithm
void priority_scheduling(Job *jobs, int n) {
    // Sort the jobs based on their priority
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Find the minimum arrival time among the jobs
    int min_arrival_time = find_min_arrival_time(jobs, n);

    // Initialize the current time to the minimum arrival time
    int current_time = min_arrival_time;

    // While there are still jobs to be completed
    while (true) {
        // Find the first job that has arrived and has not been completed
        int next_job_index = -1;
        for (int i = 0; i < n; i++) {
            if (jobs[i].arrival_time <= current_time && !jobs[i].completed) {
                next_job_index = i;
                break;
            }
        }

        // If no job has arrived, increment the current time
        if (next_job_index == -1) {
            current_time++;
            continue;
        }

        // Execute the next job
        Job next_job = jobs[next_job_index];
        current_time += next_job.burst_time;
        next_job.completed = true;

        // Print the job's details
        printf("Job %d completed at time %d\n", next_job.priority, current_time);

        // Check if all jobs have been completed
        bool all_jobs_completed = true;
        for (int i = 0; i < n; i++) {
            if (!jobs[i].completed) {
                all_jobs_completed = false;
                break;
            }
        }

        // If all jobs have been completed, break out of the loop
        if (all_jobs_completed) {
            break;
        }
    }
}

// Main function
int main() {
    // Initialize the set of jobs
    Job jobs[] = {
        {0, 4, 1},
        {1, 2, 2},
        {2, 5, 3},
        {3, 1, 4},
        {4, 3, 5}
    };
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs using the priority scheduling algorithm
    priority_scheduling(jobs, n);

    return 0;
}