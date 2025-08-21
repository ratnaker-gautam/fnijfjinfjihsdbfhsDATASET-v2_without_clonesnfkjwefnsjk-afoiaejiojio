//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

// A data structure to represent a job
struct Job {
    char id; // Job ID
    int deadline; // Deadline of the job
    int profit; // Profit of the job
};

// A function to compare two jobs based on their deadlines
int compare(const void *a, const void *b) {
    return ((struct Job *)a)->deadline - ((struct Job *)b)->deadline;
}

// A function to print the jobs in a given order
void printJobs(struct Job jobs[], int n) {
    qsort(jobs, n, sizeof(struct Job), compare);

    printf("Job ID  Deadline  Profit\n");
    for (int i = 0; i < n; i++) {
        printf("%c  %d  %d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);
    }
}

// A function to schedule jobs greedily
void scheduleJobs(struct Job jobs[], int n) {
    // Sort the jobs by their deadlines
    qsort(jobs, n, sizeof(struct Job), compare);

    // Create an array to store the scheduled jobs
    int scheduled[n];

    // Initialize the scheduled array to -1
    for (int i = 0; i < n; i++) {
        scheduled[i] = -1;
    }

    // Iterate over the jobs and schedule them in the first available slot
    int profit = 0;
    for (int i = 0; i < n; i++) {
        for (int j = jobs[i].deadline - 1; j >= 0; j--) {
            if (scheduled[j] == -1) {
                scheduled[j] = i;
                profit += jobs[i].profit;
                break;
            }
        }
    }

    // Print the scheduled jobs
    printf("Scheduled jobs:\n");
    printJobs(jobs, n);

    // Print the total profit
    printf("Total profit: %d\n", profit);
}

// A function to generate a random set of jobs
void generateJobs(struct Job jobs[], int n) {
    for (int i = 0; i < n; i++) {
        jobs[i].id = 'A' + i;
        jobs[i].deadline = rand() % n + 1;
        jobs[i].profit = rand() % 100 + 1;
    }
}

// A function to test the scheduleJobs function
void testScheduleJobs() {
    // Create a set of jobs
    struct Job jobs[] = {
        {'A', 2, 100},
        {'B', 1, 19},
        {'C', 2, 27},
        {'D', 1, 25},
        {'E', 3, 15},
    };

    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Schedule the jobs
    scheduleJobs(jobs, n);
}

int main() {
    // Test the scheduleJobs function
    testScheduleJobs();

    return 0;
}