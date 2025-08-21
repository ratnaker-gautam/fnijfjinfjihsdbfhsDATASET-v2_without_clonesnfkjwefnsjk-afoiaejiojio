//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the structure of a fitness tracker entry
typedef struct {
  time_t timestamp;
  int steps;
  int distance;
  int calories;
  int heart_rate;
} fitness_tracker_entry;

// Define the maximum number of entries to store
#define MAX_ENTRIES 100

// Create an array to store the fitness tracker entries
fitness_tracker_entry entries[MAX_ENTRIES];

// Initialize the fitness tracker
void init_fitness_tracker() {
  // Set all entries to zero
  memset(entries, 0, sizeof(entries));
}

// Add an entry to the fitness tracker
void add_entry(fitness_tracker_entry entry) {
  // Find the first empty entry
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    if (entries[i].timestamp == 0) {
      break;
    }
  }

  // If there is an empty entry, add the new entry
  if (i < MAX_ENTRIES) {
    entries[i] = entry;
  }
}

// Print the fitness tracker entries
void print_entries() {
  // Print the header
  printf("Timestamp\tSteps\tDistance\tCalories\tHeart Rate\n");

  // Print each entry
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    if (entries[i].timestamp != 0) {
      printf("%ld\t%d\t%d\t%d\t%d\n", entries[i].timestamp, entries[i].steps, entries[i].distance, entries[i].calories, entries[i].heart_rate);
    }
  }
}

// Get the total number of steps taken
int get_total_steps() {
  // Initialize the total to zero
  int total = 0;

  // Add up the steps from each entry
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    total += entries[i].steps;
  }

  // Return the total
  return total;
}

// Get the total distance traveled
int get_total_distance() {
  // Initialize the total to zero
  int total = 0;

  // Add up the distance from each entry
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    total += entries[i].distance;
  }

  // Return the total
  return total;
}

// Get the total calories burned
int get_total_calories() {
  // Initialize the total to zero
  int total = 0;

  // Add up the calories from each entry
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    total += entries[i].calories;
  }

  // Return the total
  return total;
}

// Get the average heart rate
int get_average_heart_rate() {
  // Initialize the total to zero
  int total = 0;

  // Add up the heart rate from each entry
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    total += entries[i].heart_rate;
  }

  // Calculate the average
  int average = total / MAX_ENTRIES;

  // Return the average
  return average;
}

// Main function
int main() {
  // Initialize the fitness tracker
  init_fitness_tracker();

  // Add some sample entries
  fitness_tracker_entry entry1 = {time(NULL), 1000, 1000, 500, 70};
  add_entry(entry1);
  fitness_tracker_entry entry2 = {time(NULL), 2000, 2000, 1000, 80};
  add_entry(entry2);
  fitness_tracker_entry entry3 = {time(NULL), 3000, 3000, 1500, 90};
  add_entry(entry3);

  // Print the fitness tracker entries
  print_entries();

  // Get the total number of steps taken
  int total_steps = get_total_steps();
  printf("Total steps: %d\n", total_steps);

  // Get the total distance traveled
  int total_distance = get_total_distance();
  printf("Total distance: %d\n", total_distance);

  // Get the total calories burned
  int total_calories = get_total_calories();
  printf("Total calories: %d\n", total_calories);

  // Get the average heart rate
  int average_heart_rate = get_average_heart_rate();
  printf("Average heart rate: %d\n", average_heart_rate);

  // Return 0 to indicate success
  return 0;
}