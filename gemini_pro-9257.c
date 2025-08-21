//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// A task is represented by a pair of arrival time and processing time
struct task {
  int arrival;
  int process;
};

// A comparison function for sorting tasks by arrival time
int compare_arrival(const void *a, const void *b) {
  const struct task *ta = (const struct task *)a;
  const struct task *tb = (const struct task *)b;

  return ta->arrival - tb->arrival;
}

// A greedy algorithm for scheduling tasks to minimize the total completion time
int schedule_tasks(struct task tasks[], int n) {
  // Sort tasks by arrival time
  qsort(tasks, n, sizeof(struct task), compare_arrival);

  // Initialize the current time and the total completion time
  int current_time = 0;
  int total_completion_time = 0;

  // Iterate over the tasks
  for (int i = 0; i < n; i++) {
    // If the current time is greater than or equal to the arrival time of the current task,
    // then the current task can be started immediately
    if (current_time >= tasks[i].arrival) {
      // Update the current time
      current_time += tasks[i].process;
    } else {
      // Otherwise, the current task must wait until the current time is greater than or equal to the arrival time
      current_time = tasks[i].arrival + tasks[i].process;
    }

    // Update the total completion time
    total_completion_time += current_time - tasks[i].arrival;
  }

  // Return the total completion time
  return total_completion_time;
}

// A test function
int main() {
  // Create an array of tasks
  struct task tasks[] = {
    {0, 3},
    {1, 2},
    {2, 1},
    {3, 4},
    {4, 1},
  };

  // Get the number of tasks
  int n = sizeof(tasks) / sizeof(struct task);

  // Schedule the tasks
  int total_completion_time = schedule_tasks(tasks, n);

  // Print the total completion time
  printf("Total completion time: %d\n", total_completion_time);

  return 0;
}