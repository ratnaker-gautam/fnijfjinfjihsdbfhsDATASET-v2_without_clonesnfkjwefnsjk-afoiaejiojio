//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: calm
#include <stdio.h>

// Structure to represent a single job
struct Job {
    int id;         // Job ID
    int deadline;   // Deadline of job
    int profit;     // Profit if job is completed before deadline
};

// Function to compare two jobs based on their profit
int compareJobs(const void* a, const void* b) {
    struct Job* job1 = (struct Job*)a;
    struct Job* job2 = (struct Job*)b;
    return job2->profit - job1->profit; // Sort in descending order of profit
}

// Function to schedule jobs to maximize profit
void scheduleJobs(struct Job jobs[], int n) {
    // Sort the jobs based on profit
    qsort(jobs, n, sizeof(struct Job), compareJobs);

    // Array to keep track of free time slots
    int result[n]; 
    // Initialize all slots as free
    for (int i = 0; i < n; i++)
        result[i] = -1; 

    // Array to keep track of whether the slot is filled
    int slot[n]; 
    // Initialize all slots as free
    for (int i = 0; i < n; i++)
        slot[i] = 0; 

    // Iterate through all the jobs
    for (int i = 0; i < n; i++) {
        // Find a free slot for this job (going backwards)
        for (int j = (jobs[i].deadline < n ? jobs[i].deadline : n) - 1; j >= 0; j--) {
            if (slot[j] == 0) { // If slot is free
                slot[j] = 1; // Fill the slot
                result[j] = jobs[i].id; // Store the job ID
                break; // Break after assigning the job
            }
        }
    }

    // Print the scheduled jobs
    printf("Scheduled Jobs: ");
    for (int i = 0; i < n; i++) {
        if (result[i] != -1)
            printf("Job %d ", result[i]);
    }
    printf("\n");
}

int main() {
    // Example jobs to schedule
    struct Job jobs[] = {
        {1, 2, 100}, 
        {2, 1, 19}, 
        {3, 2, 27}, 
        {4, 1, 25}, 
        {5, 3, 15}
    };
    
    // Number of jobs
    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Call the function to schedule the jobs
    scheduleJobs(jobs, n);

    return 0;
}