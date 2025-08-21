//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int arrival_time;   // Arrival time of the job
    int burst_time;     // Burst time of the job
} Job;

// Structure to store the output
typedef struct Output {
    int job_id;        // Job ID
    int start_time;    // Start time of the job
    int end_time;      // End time of the job
} Output;

// Function to compare jobs by their arrival times
int compare_jobs(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;

    return job1->arrival_time - job2->arrival_time;
}

// Function to find the minimum completion time for a set of jobs
int find_min_completion_time(Job *jobs, int n, Output *output) {
    // Sort the jobs by their arrival times
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize the output array
    for (int i = 0; i < n; i++) {
        output[i].job_id = -1;
        output[i].start_time = -1;
        output[i].end_time = -1;
    }

    // Initialize the current time to the arrival time of the first job
    int current_time = jobs[0].arrival_time;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // Find the job with the earliest arrival time that has not been scheduled yet
        int earliest_job_index = -1;
        for (int j = 0; j < n; j++) {
            if (jobs[j].arrival_time <= current_time && jobs[j].id != -1) {
                if (earliest_job_index == -1 || jobs[j].arrival_time < jobs[earliest_job_index].arrival_time) {
                    earliest_job_index = j;
                }
            }
        }

        // If there are no jobs to schedule, move the current time to the next job's arrival time
        if (earliest_job_index == -1) {
            current_time = jobs[i].arrival_time;
            continue;
        }

        // Schedule the job with the earliest arrival time
        output[i].job_id = jobs[earliest_job_index].id;
        output[i].start_time = current_time;
        output[i].end_time = current_time + jobs[earliest_job_index].burst_time;

        // Update the current time to the end time of the scheduled job
        current_time = output[i].end_time;

        // Mark the job as scheduled
        jobs[earliest_job_index].id = -1;
    }

    // Calculate the minimum completion time
    int min_completion_time = 0;
    for (int i = 0; i < n; i++) {
        min_completion_time += output[i].end_time - jobs[i].arrival_time;
    }

    return min_completion_time;
}

// Driver code to test the find_min_completion_time function
int main() {
    // Create a set of jobs
    Job jobs[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 1},
        {4, 6, 2},
        {5, 8, 4}
    };

    // Find the minimum completion time
    Output output[5];
    int min_completion_time = find_min_completion_time(jobs, 5, output);

    // Print the output
    printf("Minimum completion time: %d\n", min_completion_time);
    printf("Output:\n");
    for (int i = 0; i < 5; i++) {
        printf("Job ID: %d, Start time: %d, End time: %d\n", output[i].job_id, output[i].start_time, output[i].end_time);
    }

    return 0;
}