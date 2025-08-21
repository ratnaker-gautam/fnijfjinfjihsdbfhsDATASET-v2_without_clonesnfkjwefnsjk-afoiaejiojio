//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: ultraprecise
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the fitness tracker data structure
typedef struct {
  uint32_t steps;
  double distance;
  uint32_t calories;
  time_t timestamp;
} FitnessData;

// Define the fitness tracker database
FitnessData fitness_database[100];

// Initialize the fitness tracker database
void init_fitness_database() {
  for (int i = 0; i < 100; i++) {
    fitness_database[i].steps = 0;
    fitness_database[i].distance = 0.0;
    fitness_database[i].calories = 0;
    fitness_database[i].timestamp = time(NULL);
  }
}

// Add a new fitness data entry to the database
void add_fitness_data(FitnessData *data) {
  for (int i = 0; i < 100; i++) {
    if (fitness_database[i].timestamp == 0) {
      fitness_database[i] = *data;
      break;
    }
  }
}

// Get the fitness data for a given day
FitnessData *get_fitness_data_for_day(time_t day) {
  for (int i = 0; i < 100; i++) {
    if (fitness_database[i].timestamp == day) {
      return &fitness_database[i];
    }
  }
  return NULL;
}

// Print the fitness data for a given day
void print_fitness_data_for_day(time_t day) {
  FitnessData *data = get_fitness_data_for_day(day);
  if (data == NULL) {
    printf("No fitness data for day %ld\n", day);
    return;
  }
  printf("Steps: %d\n", data->steps);
  printf("Distance: %.2f\n", data->distance);
  printf("Calories: %d\n", data->calories);
  printf("Timestamp: %ld\n", data->timestamp);
}

// Main function
int main() {
  // Initialize the fitness tracker database
  init_fitness_database();

  // Add some sample fitness data
  FitnessData data1 = {1000, 1.0, 100, time(NULL)};
  add_fitness_data(&data1);
  FitnessData data2 = {2000, 2.0, 200, time(NULL)};
  add_fitness_data(&data2);
  FitnessData data3 = {3000, 3.0, 300, time(NULL)};
  add_fitness_data(&data3);

  // Print the fitness data for each day
  print_fitness_data_for_day(data1.timestamp);
  print_fitness_data_for_day(data2.timestamp);
  print_fitness_data_for_day(data3.timestamp);

  return 0;
}