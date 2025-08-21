//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a job
typedef struct job {
    int arrival_time;
    int processing_time;
    int profit;
} job;

// Comparator function to sort jobs in descending order of profit
int compare_jobs(const void *a, const void *b) {
    struct job *j1 = (struct job *)a;
    struct job *j2 = (struct job *)b;

    return j2->profit - j1->profit;
}

// Function to find the maximum profit sequence of jobs
int find_max_profit_sequence(struct job jobs[], int n) {
    // Sort jobs in descending order of profit
    qsort(jobs, n, sizeof(struct job), compare_jobs);

    // Initialize the current time to 0
    int current_time = 0;

    // Initialize the maximum profit to 0
    int max_profit = 0;

    // Iterate over jobs and add them to the sequence if they do not overlap with any previous job
    for (int i = 0; i < n; i++) {
        if (jobs[i].arrival_time >= current_time) {
            max_profit += jobs[i].profit;
            current_time = jobs[i].arrival_time + jobs[i].processing_time;
        }
    }

    return max_profit;
}

// Main function
int main() {
    // Create an array of jobs
    struct job jobs[] = {
        {0, 3, 10},
        {1, 2, 5},
        {2, 1, 7},
        {3, 4, 8},
        {4, 2, 6}
    };

    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Find the maximum profit sequence of jobs
    int max_profit = find_max_profit_sequence(jobs, n);

    // Print the maximum profit
    printf("The maximum profit is: %d\n", max_profit);

    return 0;
}