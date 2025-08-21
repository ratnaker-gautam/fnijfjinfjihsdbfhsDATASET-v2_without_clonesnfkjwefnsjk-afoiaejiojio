//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// A structure to represent a job
typedef struct Job {
  char id;         // Job ID
  int deadline;    // Deadline of the job
  int profit;      // Profit associated with the job
} Job;

// A function to compare two jobs based on their profit
int compare(const void *a, const void *b) {
  Job *job1 = (Job *)a;
  Job *job2 = (Job *)b;
  return job2->profit - job1->profit;
}

// A function to schedule jobs using greedy algorithm
void scheduleJobs(Job jobs[], int n) {
  // Sort the jobs in descending order of profit
  qsort(jobs, n, sizeof(Job), compare);

  // Create an array to store the scheduled jobs
  int scheduled[n];
  memset(scheduled, 0, sizeof(scheduled));

  // Initialize the number of scheduled jobs
  int numScheduled = 0;

  // Iterate over the jobs
  for (int i = 0; i < n; i++) {
    // Find the first available slot for the job
    int j;
    for (j = jobs[i].deadline - 1; j >= 0; j--) {
      if (scheduled[j] == 0) {
        break;
      }
    }

    // If a slot is found, schedule the job
    if (j >= 0) {
      scheduled[j] = jobs[i].id;
      numScheduled++;
    }
  }

  // Print the scheduled jobs
  printf("Scheduled jobs: ");
  for (int i = 0; i < numScheduled; i++) {
    printf("%c ", scheduled[i]);
  }
  printf("\n");

  // Calculate the total profit
  int totalProfit = 0;
  for (int i = 0; i < numScheduled; i++) {
    totalProfit += jobs[scheduled[i] - 'A'].profit;
  }

  // Print the total profit
  printf("Total profit: %d\n", totalProfit);
}

// Driver code
int main() {
  // Create an array of jobs
  Job jobs[] = {
    {'A', 2, 100},
    {'B', 1, 19},
    {'C', 2, 27},
    {'D', 1, 25},
    {'E', 3, 15},
  };

  // Number of jobs
  int n = sizeof(jobs) / sizeof(Job);

  // Schedule the jobs
  scheduleJobs(jobs, n);

  return 0;
}