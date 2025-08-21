//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Define the maximum number of jobs
#define MAX_JOBS 100

// Structure to represent a job
typedef struct Job {
    int id;         // Job ID
    int arrival;    // Arrival time of the job
    int burst;      // Burst time of the job
} Job;

// Function to compare jobs by their arrival time
int compareJobs(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->arrival - job2->arrival;
}

// Function to find the minimum burst time job from a set of jobs
Job *findMinBurstTimeJob(Job *jobs, int numJobs, int currentTime) {
    Job *minJob = NULL;
    int minBurstTime = INT_MAX;
    for (int i = 0; i < numJobs; i++) {
        if (jobs[i].arrival <= currentTime && jobs[i].burst < minBurstTime) {
            minJob = &jobs[i];
            minBurstTime = jobs[i].burst;
        }
    }
    return minJob;
}

// Function to schedule jobs using the Shortest Job First (SJF) algorithm
void scheduleJobsSJF(Job *jobs, int numJobs) {
    // Sort the jobs by their arrival time
    qsort(jobs, numJobs, sizeof(Job), compareJobs);

    // Initialize the current time to 0
    int currentTime = 0;

    // Initialize the total waiting time and turnaround time
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    // Loop through the jobs and schedule them
    for (int i = 0; i < numJobs; i++) {
        // Find the job with the minimum burst time
        Job *minJob = findMinBurstTimeJob(jobs, numJobs, currentTime);

        // Update the current time
        currentTime += minJob->burst;

        // Calculate the waiting time for the job
        int waitingTime = currentTime - minJob->arrival - minJob->burst;
        totalWaitingTime += waitingTime;

        // Calculate the turnaround time for the job
        int turnaroundTime = currentTime - minJob->arrival;
        totalTurnaroundTime += turnaroundTime;

        // Print the job details
        printf("Job %d: waiting time = %d, turnaround time = %d\n", minJob->id, waitingTime, turnaroundTime);
    }

    // Calculate the average waiting time and average turnaround time
    float avgWaitingTime = (float)totalWaitingTime / numJobs;
    float avgTurnaroundTime = (float)totalTurnaroundTime / numJobs;

    // Print the average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", avgWaitingTime);
    printf("Average turnaround time: %.2f\n", avgTurnaroundTime);
}

// Main function
int main() {
    // Initialize the jobs
    Job jobs[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 1},
        {4, 6, 2},
        {5, 8, 4}
    };

    // Number of jobs
    int numJobs = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs using the SJF algorithm
    scheduleJobsSJF(jobs, numJobs);

    return 0;
}