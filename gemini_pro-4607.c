//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A struct to represent a job
typedef struct job {
    int arrival_time;
    int processing_time;
} job;

// A function to compare two jobs by their arrival times
int compare_jobs_by_arrival_time(const void *a, const void *b) {
    const job *job1 = (const job *)a;
    const job *job2 = (const job *)b;

    return job1->arrival_time - job2->arrival_time;
}

// A function to schedule jobs using the shortest job first algorithm
void schedule_jobs_shortest_job_first(job jobs[], int n) {
    // Sort the jobs by their arrival times
    qsort(jobs, n, sizeof(job), compare_jobs_by_arrival_time);

    // Initialize the current time to 0
    int current_time = 0;

    // Initialize the total waiting time to 0
    int total_waiting_time = 0;

    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // If the current time is less than the arrival time of the job, then wait until the arrival time of the job
        if (current_time < jobs[i].arrival_time) {
            current_time = jobs[i].arrival_time;
        }

        // Update the total waiting time by the difference between the current time and the arrival time of the job
        total_waiting_time += current_time - jobs[i].arrival_time;

        // Update the current time by the processing time of the job
        current_time += jobs[i].processing_time;
    }

    // Calculate the average waiting time
    float average_waiting_time = (float)total_waiting_time / n;

    // Print the average waiting time
    printf("Average waiting time: %.2f\n", average_waiting_time);
}

// A function to generate random jobs
void generate_random_jobs(job jobs[], int n) {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate random arrival times and processing times for the jobs
    for (int i = 0; i < n; i++) {
        jobs[i].arrival_time = rand() % 100;
        jobs[i].processing_time = rand() % 100;
    }
}

// A function to print the jobs
void print_jobs(job jobs[], int n) {
    // Iterate over the jobs
    for (int i = 0; i < n; i++) {
        // Print the arrival time and processing time of the job
        printf("Job %d: Arrival time = %d, Processing time = %d\n", i + 1, jobs[i].arrival_time, jobs[i].processing_time);
    }
}

// A function to test the shortest job first algorithm
void test_shortest_job_first() {
    // Generate 10 random jobs
    job jobs[10];
    generate_random_jobs(jobs, 10);

    // Print the jobs
    print_jobs(jobs, 10);

    // Schedule the jobs using the shortest job first algorithm
    schedule_jobs_shortest_job_first(jobs, 10);
}

// The main function
int main() {
    // Test the shortest job first algorithm
    test_shortest_job_first();

    return 0;
}