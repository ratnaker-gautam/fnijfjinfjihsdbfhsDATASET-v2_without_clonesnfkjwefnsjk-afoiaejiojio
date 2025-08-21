//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// A job has an arrival time, a deadline, and a profit
typedef struct Job {
  int arrival_time;
  int deadline;
  int profit;
} Job;

// Comparison function for sorting jobs by decreasing profit
int compare_jobs_by_profit(const void *a, const void *b) {
  const Job *job1 = (const Job *)a;
  const Job *job2 = (const Job *)b;
  return job2->profit - job1->profit;
}

// Greedy algorithm for scheduling jobs to maximize profit
int schedule_jobs(Job jobs[], int n) {
  // Sort jobs by decreasing profit
  qsort(jobs, n, sizeof(Job), compare_jobs_by_profit);

  // Initialize a table to store the maximum profit for each time slot
  int max_profit[n + 1];
  for (int i = 0; i <= n; i++) {
    max_profit[i] = 0;
  }

  // Iterate over jobs in sorted order
  for (int i = 0; i < n; i++) {
    // Find the latest time slot that the job can be scheduled in without violating its deadline
    int latest_time_slot = jobs[i].deadline;
    while (latest_time_slot > 0 && max_profit[latest_time_slot] >= jobs[i].profit) {
      latest_time_slot--;
    }

    // If the job can be scheduled in the current time slot, update the maximum profit for that time slot
    if (latest_time_slot > 0) {
      max_profit[latest_time_slot] = max_profit[latest_time_slot - 1] + jobs[i].profit;
    }
  }

  // Return the maximum profit
  return max_profit[n];
}

// Driver code
int main() {
  // Initialize an array of jobs
  Job jobs[] = {
    {0, 2, 10},
    {1, 3, 5},
    {2, 3, 15},
    {3, 4, 20},
    {4, 5, 18},
  };

  // Calculate the number of jobs
  int n = sizeof(jobs) / sizeof(jobs[0]);

  // Schedule jobs to maximize profit
  int max_profit = schedule_jobs(jobs, n);

  // Print the maximum profit
  printf("Maximum profit: %d\n", max_profit);

  return 0;
}