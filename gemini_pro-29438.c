//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a job
typedef struct Job {
    int arrival_time;
    int burst_time;
    int priority;
} Job;

// Function to sort the jobs according to their arrival time
int compare_arrival_time(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->arrival_time - job2->arrival_time;
}

// Function to sort the jobs according to their priority
int compare_priority(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->priority - job2->priority;
}

// Function to schedule the jobs using priority scheduling algorithm
void priority_scheduling(Job jobs[], int n) {
    // Sort the jobs according to their arrival time
    qsort(jobs, n, sizeof(Job), compare_arrival_time);

    // Initialize the current time to the arrival time of the first job
    int current_time = jobs[0].arrival_time;

    // Initialize the waiting time of each job to 0
    int waiting_time[n];
    for (int i = 0; i < n; i++) {
        waiting_time[i] = 0;
    }

    // Initialize the turnaround time of each job to 0
    int turnaround_time[n];
    for (int i = 0; i < n; i++) {
        turnaround_time[i] = 0;
    }

    // Schedule the jobs
    for (int i = 0; i < n; i++) {
        // Find the job with the highest priority among the jobs that have arrived
        int highest_priority_job = -1;
        for (int j = 0; j < n; j++) {
            if (jobs[j].arrival_time <= current_time && (highest_priority_job == -1 || jobs[j].priority > jobs[highest_priority_job].priority)) {
                highest_priority_job = j;
            }
        }

        // If no job has arrived, then wait until the next job arrives
        if (highest_priority_job == -1) {
            current_time++;
            i--;
            continue;
        }

        // Execute the job with the highest priority
        current_time += jobs[highest_priority_job].burst_time;

        // Calculate the waiting time of the job
        waiting_time[highest_priority_job] = current_time - jobs[highest_priority_job].arrival_time - jobs[highest_priority_job].burst_time;

        // Calculate the turnaround time of the job
        turnaround_time[highest_priority_job] = current_time - jobs[highest_priority_job].arrival_time;
    }

    // Calculate the average waiting time and average turnaround time
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    for (int i = 0; i < n; i++) {
        total_waiting_time += waiting_time[i];
        total_turnaround_time += turnaround_time[i];
    }

    float average_waiting_time = (float)total_waiting_time / n;
    float average_turnaround_time = (float)total_turnaround_time / n;

    printf("Priority Scheduling\n");
    printf("Average waiting time: %.2f\n", average_waiting_time);
    printf("Average turnaround time: %.2f\n", average_turnaround_time);
}

int main() {
    // Create an array of jobs
    Job jobs[] = {
        {0, 4, 3},
        {1, 2, 2},
        {3, 3, 1},
        {5, 2, 4},
        {7, 1, 5}
    };

    int n = sizeof(jobs) / sizeof(jobs[0]);

    // Sort the jobs according to their arrival time
    qsort(jobs, n, sizeof(Job), compare_arrival_time);

    // Sort the jobs according to their priority
    qsort(jobs, n, sizeof(Job), compare_priority);

    // Schedule the jobs using priority scheduling algorithm
    priority_scheduling(jobs, n);

    return 0;
}