//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data structure to represent a job
typedef struct Job {
    int id;           // Job ID
    int priority;     // Job priority
    int arrival_time; // Job arrival time
    int service_time; // Job service time
} Job;

// Function to compare jobs based on priority
int compare_jobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->priority - job2->priority;
}

// Function to perform the greedy algorithm for job scheduling
void greedy_job_scheduling(Job jobs[], int n) {
    // Sort jobs in descending order of priority
    qsort(jobs, n, sizeof(Job), compare_jobs);

    // Initialize the schedule (i.e., a list of time slots)
    int schedule[n];
    memset(schedule, 0, sizeof(schedule));

    // Keep track of the current time slot
    int current_time = 0;

    // Iterate over the sorted jobs
    for (int i = 0; i < n; i++) {
        // Find the next available time slot
        int next_slot = current_time;
        while (next_slot < n && schedule[next_slot] != 0) {
            next_slot++;
        }

        // If a time slot is available, schedule the job
        if (next_slot < n) {
            schedule[next_slot] = jobs[i].id;
            current_time = next_slot + jobs[i].service_time;
        }
    }

    // Print the schedule
    printf("Greedy Job Scheduling:\n");
    for (int i = 0; i < n; i++) {
        printf("Time Slot %d: Job %d\n", i + 1, schedule[i]);
    }
}

// Driver function
int main() {
    // Initialize job data
    Job jobs[] = {
        {1, 3, 0, 5},
        {2, 1, 2, 2},
        {3, 4, 6, 4},
        {4, 2, 8, 3},
    };
    int n = sizeof(jobs) / sizeof(Job);

    // Perform greedy job scheduling
    greedy_job_scheduling(jobs, n);

    return 0;
}