//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of jobs
#define MAX_JOBS 100

// Define the structure of a job
typedef struct job {
    int id;             // The ID of the job
    int arrival_time;   // The arrival time of the job
    int processing_time; // The processing time of the job
} job;

// Define the comparison function for sorting jobs by arrival time
int compare_arrival_time(const void *a, const void *b) {
    const job *job1 = (const job *)a;
    const job *job2 = (const job *)b;

    return job1->arrival_time - job2->arrival_time;
}

// Define the comparison function for sorting jobs by processing time
int compare_processing_time(const void *a, const void *b) {
    const job *job1 = (const job *)a;
    const job *job2 = (const job *)b;

    return job1->processing_time - job2->processing_time;
}

// Function to find the minimum number of processors needed to complete all jobs
int find_minimum_processors(job jobs[], int n) {
    // Sort the jobs by arrival time
    qsort(jobs, n, sizeof(job), compare_arrival_time);

    // Initialize the number of processors to 1
    int num_processors = 1;

    // Initialize the current time to 0
    int current_time = 0;

    // Initialize the array of processors
    int processors[MAX_JOBS];
    for (int i = 0; i < MAX_JOBS; i++) {
        processors[i] = -1;
    }

    // Loop over the jobs
    for (int i = 0; i < n; i++) {
        // Find the first available processor
        int available_processor = -1;
        for (int j = 0; j < num_processors; j++) {
            if (processors[j] == -1) {
                available_processor = j;
                break;
            }
        }

        // If no processor is available, increase the number of processors
        if (available_processor == -1) {
            num_processors++;
            available_processor = num_processors - 1;
        }

        // Assign the job to the available processor
        processors[available_processor] = jobs[i].id;

        // Update the current time
        current_time += jobs[i].processing_time;
    }

    // Return the number of processors
    return num_processors;
}

// Main function
int main() {
    // Initialize the array of jobs
    job jobs[] = {
        {1, 0, 3},
        {2, 2, 1},
        {3, 4, 2},
        {4, 6, 5},
        {5, 8, 4},
    };

    // Find the minimum number of processors needed to complete all jobs
    int num_processors = find_minimum_processors(jobs, 5);

    // Print the number of processors
    printf("The minimum number of processors needed is %d\n", num_processors);

    return 0;
}