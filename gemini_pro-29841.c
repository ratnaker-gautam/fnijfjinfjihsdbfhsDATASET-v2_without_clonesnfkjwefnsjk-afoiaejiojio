//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Define a structure to represent a job
typedef struct Job {
    int id;             // Job ID
    int arrival_time;   // Arrival time of the job
    int burst_time;    // Burst time of the job
} Job;

// Compare two jobs based on their arrival time
int compare_arrival_time(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->arrival_time - job2->arrival_time;
}

// Compare two jobs based on their burst time
int compare_burst_time(const void *a, const void *b) {
    const Job *job1 = (const Job *)a;
    const Job *job2 = (const Job *)b;
    return job1->burst_time - job2->burst_time;
}

// Function to find the minimum waiting time for a set of jobs
int find_min_waiting_time(Job jobs[], int n) {
    // Sort the jobs based on their arrival time
    qsort(jobs, n, sizeof(Job), compare_arrival_time);

    // Calculate the waiting time for each job
    int waiting_time[n];
    waiting_time[0] = 0;  // The waiting time for the first job is always 0
    for (int i = 1; i < n; i++) {
        waiting_time[i] = waiting_time[i - 1] + jobs[i - 1].burst_time;
    }

    // Calculate the total waiting time
    int total_waiting_time = 0;
    for (int i = 0; i < n; i++) {
        total_waiting_time += waiting_time[i];
    }

    return total_waiting_time;
}

// Function to find the minimum turnaround time for a set of jobs
int find_min_turnaround_time(Job jobs[], int n) {
    // Sort the jobs based on their burst time
    qsort(jobs, n, sizeof(Job), compare_burst_time);

    // Calculate the turnaround time for each job
    int turnaround_time[n];
    for (int i = 0; i < n; i++) {
        turnaround_time[i] = jobs[i].burst_time;
    }

    // Calculate the total turnaround time
    int total_turnaround_time = 0;
    for (int i = 0; i < n; i++) {
        total_turnaround_time += turnaround_time[i];
    }

    return total_turnaround_time;
}

// Function to find the minimum response time for a set of jobs
int find_min_response_time(Job jobs[], int n) {
    // Sort the jobs based on their arrival time
    qsort(jobs, n, sizeof(Job), compare_arrival_time);

    // Calculate the response time for each job
    int response_time[n];
    for (int i = 0; i < n; i++) {
        response_time[i] = jobs[i].arrival_time;
    }

    // Calculate the total response time
    int total_response_time = 0;
    for (int i = 0; i < n; i++) {
        total_response_time += response_time[i];
    }

    return total_response_time;
}

// Main function
int main() {
    // Create an array of jobs
    Job jobs[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 1},
        {4, 6, 2},
        {5, 8, 4}
    };

    int n = sizeof(jobs) / sizeof(Job);

    // Calculate the minimum waiting time
    int min_waiting_time = find_min_waiting_time(jobs, n);

    // Calculate the minimum turnaround time
    int min_turnaround_time = find_min_turnaround_time(jobs, n);

    // Calculate the minimum response time
    int min_response_time = find_min_response_time(jobs, n);

    // Print the results
    printf("Minimum waiting time: %d\n", min_waiting_time);
    printf("Minimum turnaround time: %d\n", min_turnaround_time);
    printf("Minimum response time: %d\n", min_response_time);

    return 0;
}