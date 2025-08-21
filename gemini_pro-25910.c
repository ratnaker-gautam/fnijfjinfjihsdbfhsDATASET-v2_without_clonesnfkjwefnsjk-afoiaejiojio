//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 10000

// Define the structure of a fitness tracker entry
typedef struct fitness_tracker_entry {
  time_t timestamp;
  int steps;
  int distance;
  int calories;
} fitness_tracker_entry;

// Create an array to store the fitness tracker entries
fitness_tracker_entry entries[MAX_STEPS];

// Initialize the fitness tracker
void init_fitness_tracker() {
  for (int i = 0; i < MAX_STEPS; i++) {
    entries[i].timestamp = 0;
    entries[i].steps = 0;
    entries[i].distance = 0;
    entries[i].calories = 0;
  }
}

// Add a new fitness tracker entry
void add_fitness_tracker_entry(time_t timestamp, int steps, int distance, int calories) {
  // Find the first empty slot in the array
  int i = 0;
  while (entries[i].timestamp != 0) {
    i++;
  }

  // Add the new entry to the array
  entries[i].timestamp = timestamp;
  entries[i].steps = steps;
  entries[i].distance = distance;
  entries[i].calories = calories;
}

// Print the fitness tracker entries
void print_fitness_tracker_entries() {
  for (int i = 0; i < MAX_STEPS; i++) {
    if (entries[i].timestamp != 0) {
      printf("Timestamp: %s", ctime(&entries[i].timestamp));
      printf("Steps: %d\n", entries[i].steps);
      printf("Distance: %d meters\n", entries[i].distance);
      printf("Calories: %d\n", entries[i].calories);
      printf("\n");
    }
  }
}

// Main function
int main() {
  // Initialize the fitness tracker
  init_fitness_tracker();

  // Add some sample fitness tracker entries
  add_fitness_tracker_entry(time(NULL), 1000, 1000, 100);
  add_fitness_tracker_entry(time(NULL), 2000, 2000, 200);
  add_fitness_tracker_entry(time(NULL), 3000, 3000, 300);

  // Print the fitness tracker entries
  print_fitness_tracker_entries();

  return 0;
}