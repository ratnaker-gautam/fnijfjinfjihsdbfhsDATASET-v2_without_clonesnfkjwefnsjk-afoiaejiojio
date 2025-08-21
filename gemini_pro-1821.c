//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int deadline;       // Deadline of the job
    int profit;         // Profit associated with the job
} Job;

// Function to compare two jobs based on their deadlines
int compare(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;
    return job1->deadline - job2->deadline;
}

// Function to schedule jobs using Greedy Algorithm
void scheduleJobs(Job jobs[], int n) {
    // Sort the jobs based on their deadlines in ascending order
    qsort(jobs, n, sizeof(Job), compare);

    // Create an array to store the selected jobs
    int selected[n];
    memset(selected, 0, sizeof(selected));

    // Initialize the current time to 0
    int currentTime = 0;

    // Iterate through the jobs in the sorted order
    for (int i = 0; i < n; i++) {
        // Find the latest time slot that is available before the deadline of the current job
        int latestTimeSlot = -1;
        for (int j = currentTime + 1; j <= jobs[i].deadline; j++) {
            if (selected[j] == 0) {
                latestTimeSlot = j;
            }
        }

        // If a time slot is found, schedule the job in that time slot
        if (latestTimeSlot != -1) {
            selected[latestTimeSlot] = 1;
            currentTime = latestTimeSlot;
        }
    }

    // Print the selected jobs
    printf("Selected Jobs:\n");
    for (int i = 0; i < n; i++) {
        if (selected[i] == 1) {
            printf("Job ID: %d, Deadline: %d, Profit: %d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);
        }
    }
}

// Main function to test the greedy algorithm for job scheduling
int main() {
    // Create an array of jobs
    Job jobs[] = {{1, 2, 50}, {2, 1, 10}, {3, 3, 20}, {4, 2, 30}, {5, 1, 40}};
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs
    scheduleJobs(jobs, n);

    return 0;
}