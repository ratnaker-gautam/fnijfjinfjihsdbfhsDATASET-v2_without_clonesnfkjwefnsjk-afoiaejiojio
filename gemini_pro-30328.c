//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A job has a start time, an end time, and a profit.
typedef struct Job {
    int start;
    int end;
    int profit;
} Job;

// A comparator function to sort the jobs in ascending order of end times.
int compareJobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->end - job2->end;
}

// A function to find the latest non-overlapping job.
Job *findLatestNonOverlappingJob(Job *jobs, int n) {
    Job *latestJob = NULL;
    int latestEndTime = 0;
    
    for (int i = 0; i < n; i++) {
        if (jobs[i].start >= latestEndTime) {
            latestJob = &jobs[i];
            latestEndTime = jobs[i].end;
        }
    }
    
    return latestJob;
}

// A function to find the maximum profit by scheduling jobs.
int findMaxProfit(Job *jobs, int n) {
    // Sort the jobs in ascending order of end times.
    qsort(jobs, n, sizeof(Job), compareJobs);
    
    int profit = 0;
    Job *prevJob = NULL;
    
    for (int i = 0; i < n; i++) {
        Job *job = &jobs[i];
        
        // If the job doesn't overlap with the previous job, add it to the schedule.
        if (prevJob == NULL || prevJob->end <= job->start) {
            profit += job->profit;
            prevJob = job;
        }
    }
    
    return profit;
}

int main() {
    // Create an array of jobs.
    Job jobs[] = {
        {1, 2, 100},
        {2, 5, 190},
        {3, 10, 250},
        {5, 8, 150},
        {6, 9, 180}
    };
    
    int n = sizeof(jobs) / sizeof(jobs[0]);
    
    // Find the maximum profit by scheduling jobs.
    int profit = findMaxProfit(jobs, n);
    
    printf("The maximum profit is: %d\n", profit);
    
    return 0;
}