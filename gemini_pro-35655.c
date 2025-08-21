//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

typedef struct Activity {
  int start_time;
  int end_time;
} Activity;

int compare_activities(const void *a, const void *b) {
  Activity *activity1 = (Activity *)a;
  Activity *activity2 = (Activity *)b;
  return activity1->end_time - activity2->end_time;
}

void activity_selection_greedy(Activity *activities, int n) {
  // Sort the activities by their end times
  qsort(activities, n, sizeof(Activity), compare_activities);

  // Select the first activity
  printf("Selected activity: %d-%d\n", activities[0].start_time, activities[0].end_time);

  // Iterate over the remaining activities
  int previous_end_time = activities[0].end_time;
  for (int i = 1; i < n; i++) {
    // Check if the current activity overlaps with the previously selected activity
    if (activities[i].start_time >= previous_end_time) {
      // If not, select the current activity
      printf("Selected activity: %d-%d\n", activities[i].start_time, activities[i].end_time);
      previous_end_time = activities[i].end_time;
    }
  }
}

int main() {
  // Create an array of activities
  Activity activities[] = {
    {1, 4},
    {3, 5},
    {0, 6},
    {5, 7},
    {3, 8},
    {5, 9},
    {6, 10},
    {8, 11},
    {8, 12},
    {2, 13},
  };
  int n = sizeof(activities) / sizeof(Activity);

  // Run the activity selection greedy algorithm
  activity_selection_greedy(activities, n);

  return 0;
}