//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A structure to represent a job
struct Job {
    int id;                 // Job ID
    int deadline;           // Deadline of the job
    int profit;             // Profit associated with the job
};

// A function to compare two jobs based on their deadlines
int compare(const void *a, const void *b) {
    const struct Job *job1 = (const struct Job *)a;
    const struct Job *job2 = (const struct Job *)b;

    return job1->deadline - job2->deadline;
}

// A function to schedule jobs to maximize the total profit
int scheduleJobs(struct Job jobs[], int n) {
    // Sort the jobs based on their deadlines
    qsort(jobs, n, sizeof(struct Job), compare);

    // Initialize the profit to 0
    int profit = 0;

    // A boolean array to mark the slots as available
    bool slots[n];
    for (int i = 0; i < n; i++) {
        slots[i] = false;
    }

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // Find the first available slot for the job
        int slot = jobs[i].deadline - 1;
        while (slot >= 0 && slots[slot]) {
            slot--;
        }

        // If a slot is available, schedule the job
        if (slot >= 0) {
            slots[slot] = true;
            profit += jobs[i].profit;
        }
    }

    // Return the maximum profit
    return profit;
}

// A function to generate a random set of jobs
void generateJobs(struct Job jobs[], int n) {
    for (int i = 0; i < n; i++) {
        jobs[i].id = i + 1;
        jobs[i].deadline = rand() % n + 1;
        jobs[i].profit = rand() % 100 + 1;
    }
}

// A function to print the jobs
void printJobs(struct Job jobs[], int n) {
    printf("Job ID\tDeadline\tProfit\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);
    }
}

// Main function
int main() {
    // Generate a random set of jobs
    struct Job jobs[100];
    generateJobs(jobs, 100);

    // Print the jobs
    printJobs(jobs, 100);

    // Schedule the jobs to maximize the total profit
    int profit = scheduleJobs(jobs, 100);

    // Print the maximum profit
    printf("Maximum profit: %d\n", profit);

    return 0;
}