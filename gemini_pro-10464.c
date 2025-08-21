//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STEPS 1000000

// Define a structure to store fitness data.
typedef struct fitness_data {
  int steps;
  int distance;
  int calories;
  time_t timestamp;
} fitness_data;

// Create an array of fitness data.
fitness_data data[MAX_STEPS];

// Initialize the fitness data array.
void init_fitness_data() {
  for (int i = 0; i < MAX_STEPS; i++) {
    data[i].steps = 0;
    data[i].distance = 0;
    data[i].calories = 0;
    data[i].timestamp = 0;
  }
}

// Add a new entry to the fitness data array.
void add_fitness_data(int steps, int distance, int calories, time_t timestamp) {
  // Find the first empty entry in the array.
  int index = -1;
  for (int i = 0; i < MAX_STEPS; i++) {
    if (data[i].steps == 0) {
      index = i;
      break;
    }
  }

  // If no empty entry was found, return an error.
  if (index == -1) {
    printf("Error: Fitness data array is full.\n");
    return;
  }

  // Add the new entry to the array.
  data[index].steps = steps;
  data[index].distance = distance;
  data[index].calories = calories;
  data[index].timestamp = timestamp;
}

// Print the fitness data array.
void print_fitness_data() {
  printf("Fitness Data:\n");
  printf("Steps: %d\n", data[0].steps);
  printf("Distance: %d\n", data[0].distance);
  printf("Calories: %d\n", data[0].calories);
  printf("Timestamp: %ld\n", data[0].timestamp);
}

// Main function.
int main() {
  // Initialize the fitness data array.
  init_fitness_data();

  // Add some sample data to the array.
  add_fitness_data(1000, 1000, 100, time(NULL));
  add_fitness_data(2000, 2000, 200, time(NULL));
  add_fitness_data(3000, 3000, 300, time(NULL));

  // Print the fitness data array.
  print_fitness_data();

  return 0;
}