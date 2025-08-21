//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A job has a start time, an end time, and a profit.
typedef struct job {
  int start;
  int end;
  int profit;
} job;

// Compare two jobs by their start times.
int compare_jobs(const void *a, const void *b) {
  const job *job1 = (const job *)a;
  const job *job2 = (const job *)b;
  return job1->start - job2->start;
}

// Find the maximum profit from a set of jobs.
int find_max_profit(job jobs[], int n) {
  // Sort the jobs by their start times.
  qsort(jobs, n, sizeof(job), compare_jobs);

  // Create a table to store the maximum profit for each job.
  int profit[n];
  for (int i = 0; i < n; i++) {
    profit[i] = jobs[i].profit;
  }

  // Iterate over the jobs and update the maximum profit for each job.
  for (int i = 1; i < n; i++) {
    for (int j = 0; j < i; j++) {
      // If job j can be scheduled before job i, then update the maximum profit for job i.
      if (jobs[j].end <= jobs[i].start) {
        profit[i] = fmax(profit[i], profit[j] + jobs[i].profit);
      }
    }
  }

  // Find the maximum profit from the table.
  int max_profit = 0;
  for (int i = 0; i < n; i++) {
    max_profit = fmax(max_profit, profit[i]);
  }

  return max_profit;
}

int main() {
  // Create a set of jobs.
  job jobs[] = {
    {1, 2, 10},
    {3, 4, 20},
    {5, 6, 30},
    {7, 8, 40},
    {9, 10, 50}
  };

  // Find the maximum profit from the set of jobs.
  int max_profit = find_max_profit(jobs, sizeof(jobs) / sizeof(job));

  // Print the maximum profit.
  printf("Maximum profit: %d\n", max_profit);

  return 0;
}