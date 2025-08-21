//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Declare a custom data type for activity.
typedef struct {
  int startTime;
  int endTime;
} Activity;

// Function to compare two activities based on their start times.
int compareActivities(const void* a, const void* b) {
  const Activity* activity1 = (const Activity*)a;
  const Activity* activity2 = (const Activity*)b;
  return activity1->startTime - activity2->startTime;
}

// Function to find the maximum number of non-overlapping activities.
int findMaxActivities(Activity activities[], int n) {
  // Sort the activities based on their start times.
  qsort(activities, n, sizeof(Activity), compareActivities);

  // Initialize the current activity to the first activity.
  int currentActivity = 0;

  // Initialize the count of non-overlapping activities to 1.
  int count = 1;

  // Iterate over the remaining activities.
  for (int i = 1; i < n; i++) {
    // If the current activity's end time is less than or equal to the next activity's start time,
    // then the next activity can be scheduled.
    if (activities[currentActivity].endTime <= activities[i].startTime) {
      // Update the current activity to the next activity.
      currentActivity = i;

      // Increment the count of non-overlapping activities.
      count++;
    }
  }

  // Return the count of non-overlapping activities.
  return count;
}

// Main function to test the findMaxActivities function.
int main() {
  // Create an array of activities.
  Activity activities[] = {
    {1, 2},
    {3, 4},
    {0, 6},
    {5, 7},
    {8, 9},
    {5, 9}
  };

  // Get the number of activities.
  int n = sizeof(activities) / sizeof(activities[0]);

  // Find the maximum number of non-overlapping activities.
  int maxActivities = findMaxActivities(activities, n);

  // Print the maximum number of non-overlapping activities.
  printf("The maximum number of non-overlapping activities is: %d\n", maxActivities);

  return 0;
}