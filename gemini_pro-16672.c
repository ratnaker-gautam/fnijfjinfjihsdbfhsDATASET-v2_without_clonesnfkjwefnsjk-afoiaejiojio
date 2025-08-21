//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a job
typedef struct Job {
  int id;       // Job ID
  int deadline; // Deadline of the job
  int profit;   // Profit associated with the job
} Job;

// Function to compare jobs based on their deadlines
int compareJobs(const void *a, const void *b) {
  Job *job1 = (Job *)a;
  Job *job2 = (Job *)b;

  return job1->deadline - job2->deadline;
}

// Function to find the maximum profit by scheduling jobs
int findMaxProfit(Job *jobs, int n) {
  // Sort the jobs based on their deadlines in non-decreasing order
  qsort(jobs, n, sizeof(Job), compareJobs);

  // Create an array to store the selected jobs
  int selectedJobs[n];

  // Initialize the profit to 0
  int profit = 0;

  // Iterate over the sorted jobs
  for (int i = 0; i < n; i++) {
    // Find the latest available time slot for the current job
    int latestAvailableTimeSlot = -1;
    for (int j = i; j < n; j++) {
      if (jobs[j].deadline >= i + 1) {
        latestAvailableTimeSlot = j;
        break;
      }
    }

    // If a valid time slot is found, schedule the job
    if (latestAvailableTimeSlot != -1) {
      selectedJobs[latestAvailableTimeSlot] = jobs[i].id;
      profit += jobs[i].profit;
    }
  }

  // Print the selected jobs
  printf("Selected Jobs: ");
  for (int i = 0; i < n; i++) {
    if (selectedJobs[i] != 0) {
      printf("%d ", selectedJobs[i]);
    }
  }
  printf("\n");

  // Return the maximum profit
  return profit;
}

// Main function
int main() {
  // Create an array of jobs
  Job jobs[] = {{1, 2, 100}, {2, 1, 19}, {3, 2, 27}, {4, 1, 25},
                 {5, 3, 15}};

  // Number of jobs
  int n = sizeof(jobs) / sizeof(jobs[0]);

  // Find the maximum profit
  int maxProfit = findMaxProfit(jobs, n);

  // Print the maximum profit
  printf("Maximum Profit: %d\n", maxProfit);

  return 0;
}