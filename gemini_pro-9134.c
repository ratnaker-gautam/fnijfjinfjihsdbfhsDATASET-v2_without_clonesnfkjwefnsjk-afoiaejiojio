//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an activity
typedef struct Activity {
  int start;
  int finish;
} Activity;

// Comparison function for sorting activities by finish time
int compare(const void *a, const void *b) {
  const Activity *a1 = (const Activity *)a;
  const Activity *b1 = (const Activity *)b;
  return a1->finish - b1->finish;
}

// Greedy algorithm to find the maximum number of non-overlapping activities
int maxActivities(Activity activities[], int n) {
  int i, j;
  int count = 1;  // Initialize the count of non-overlapping activities
  int finish = activities[0].finish;  // Initialize the finish time of the previous activity

  // Sort the activities by finish time
  qsort(activities, n, sizeof(Activity), compare);

  // Iterate over the remaining activities
  for (i = 1; i < n; i++) {
    if (activities[i].start >= finish) {
      // If the current activity does not overlap with the previous activity
      count++;
      finish = activities[i].finish;
    }
  }

  return count;
}

// Main function
int main() {
  // Example activities
  Activity activities[] = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 8}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 13}};
  int n = sizeof(activities) / sizeof(activities[0]);

  // Find the maximum number of non-overlapping activities
  int max = maxActivities(activities, n);

  // Print the result
  printf("The maximum number of non-overlapping activities is %d\n", max);

  return 0;
}