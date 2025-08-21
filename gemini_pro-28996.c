//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// A job has a start time, an end time, and a profit.
typedef struct {
  int start;
  int end;
  int profit;
} Job;

// Compare jobs by their end times.
int compareJobs(const void *a, const void *b) {
  const Job *job1 = (const Job *)a;
  const Job *job2 = (const Job *)b;
  return job1->end - job2->end;
}

// Find the maximum profit that can be obtained by scheduling jobs.
int findMaxProfit(Job jobs[], int n) {
  // Sort the jobs by their end times.
  qsort(jobs, n, sizeof(Job), compareJobs);

  // Initialize the maximum profit to 0.
  int maxProfit = 0;

  // Initialize the current time to 0.
  int currentTime = 0;

  // Iterate over the jobs.
  for (int i = 0; i < n; i++) {
    // If the current time is after the start time of the job, then schedule the job.
    if (currentTime >= jobs[i].start) {
      // Update the maximum profit.
      maxProfit += jobs[i].profit;

      // Update the current time.
      currentTime = jobs[i].end;
    }
  }

  // Return the maximum profit.
  return maxProfit;
}

// Test the findMaxProfit function.
int main() {
  // Create an array of jobs.
  Job jobs[] = {
    {1, 3, 5},
    {2, 5, 6},
    {4, 6, 5},
    {6, 7, 4},
    {5, 8, 11},
    {7, 9, 2}
  };

  // Find the maximum profit.
  int maxProfit = findMaxProfit(jobs, 6);

  // Print the maximum profit.
  printf("The maximum profit is %d.\n", maxProfit);

  return 0;
}