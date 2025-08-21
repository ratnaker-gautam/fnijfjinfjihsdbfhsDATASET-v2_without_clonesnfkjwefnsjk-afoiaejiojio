//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// A curious way to define a data structure for a job
typedef struct Job {
    int arrival_time;
    int processing_time;
    int job_id;
} Job;

// A curious way to compare two jobs based on their arrival times
int compare_jobs_by_arrival_time(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->arrival_time - job2->arrival_time;
}

// A curious way to schedule jobs using a greedy algorithm
void schedule_jobs_greedily(Job *jobs, int num_jobs) {
    // Sort the jobs by their arrival times
    qsort(jobs, num_jobs, sizeof(Job), compare_jobs_by_arrival_time);

    // Initialize the current time to zero
    int current_time = 0;

    // Initialize the total waiting time to zero
    int total_waiting_time = 0;

    // Iterate over the jobs
    for (int i = 0; i < num_jobs; i++) {
        // If the job has not arrived yet, wait until it arrives
        if (jobs[i].arrival_time > current_time) {
            current_time = jobs[i].arrival_time;
        }

        // Update the total waiting time
        total_waiting_time += current_time - jobs[i].arrival_time;

        // Process the job
        current_time += jobs[i].processing_time;
    }

    // Compute the average waiting time
    double average_waiting_time = (double)total_waiting_time / num_jobs;

    // Print the average waiting time
    printf("Average waiting time: %.2f\n", average_waiting_time);
}

// A curious way to generate a random set of jobs
void generate_random_jobs(Job *jobs, int num_jobs) {
    for (int i = 0; i < num_jobs; i++) {
        jobs[i].arrival_time = rand() % 100;
        jobs[i].processing_time = rand() % 100;
        jobs[i].job_id = i + 1;
    }
}

// A curious way to print a set of jobs
void print_jobs(Job *jobs, int num_jobs) {
    for (int i = 0; i < num_jobs; i++) {
        printf("Job %d: arrival time = %d, processing time = %d\n", jobs[i].job_id, jobs[i].arrival_time, jobs[i].processing_time);
    }
}

int main() {
    // Generate a random set of jobs
    const int num_jobs = 10;
    Job jobs[num_jobs];
    generate_random_jobs(jobs, num_jobs);

    // Print the jobs
    printf("Jobs:\n");
    print_jobs(jobs, num_jobs);

    // Schedule the jobs greedily
    schedule_jobs_greedily(jobs, num_jobs);

    return 0;
}