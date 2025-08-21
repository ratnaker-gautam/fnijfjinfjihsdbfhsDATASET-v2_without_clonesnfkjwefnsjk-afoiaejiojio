//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// A structure to represent a job
typedef struct Job {
    int id;  // Job ID
    int deadline;  // Deadline of the job
    int profit;  // Profit of the job
} Job;

// A function to compare two jobs based on their profit
int compare(const void *a, const void *b) {
    Job *job1 = (Job *)a;
    Job *job2 = (Job *)b;
    return (job2->profit - job1->profit);
}

// A function to print the maximum profit sequence of jobs
void printMaxProfitSequence(Job jobs[], int n) {
    // Sort the jobs in decreasing order of profit
    qsort(jobs, n, sizeof(Job), compare);

    // Initialize the profit and the deadline
    int profit = 0;
    int deadline = 0;

    // Iterate through all the jobs
    for (int i = 0; i < n; i++) {
        // If the deadline of the job is less than or equal to the current deadline, then skip the job
        if (jobs[i].deadline <= deadline) {
            continue;
        }

        // Otherwise, add the job to the sequence and update the profit and the deadline
        profit += jobs[i].profit;
        deadline = jobs[i].deadline;
        printf("Job ID: %d, Deadline: %d, Profit: %d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);
    }

    // Print the maximum profit
    printf("Maximum Profit: %d\n", profit);
}

// Driver code to test the above function
int main() {
    // Create an array of jobs
    Job jobs[] = {{1, 2, 100}, {2, 1, 19}, {3, 2, 27}, {4, 1, 25}, {5, 3, 15}};

    // Get the size of the array
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Print the maximum profit sequence of jobs
    printMaxProfitSequence(jobs, n);

    return 0;
}