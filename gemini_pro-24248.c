//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a job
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

// Function to find the maximum profit sequence of jobs
void findMaxProfitSequence(Job *jobs, int n) {
    // Sort the jobs based on their deadlines
    qsort(jobs, n, sizeof(Job), compare);

    // Initialize the profit and time
    int profit = 0;
    int time = 0;

    // Iterate through the jobs
    for (int i = 0; i < n; i++) {
        // If the current time is less than or equal to the deadline of the job
        if (time <= jobs[i].deadline) {
            // Increment the profit by the profit of the job
            profit += jobs[i].profit;

            // Increment the time by 1
            time++;
        }
    }

    // Print the maximum profit
    printf("The maximum profit is: %d\n", profit);
}

// Driver code
int main() {
    // Initialize the jobs
    Job jobs[] = {
        {1, 4, 20},
        {2, 1, 10},
        {3, 1, 40},
        {4, 1, 30},
        {5, 2, 10}
    };

    // Find the maximum profit sequence of jobs
    findMaxProfitSequence(jobs, 5);

    return 0;
}