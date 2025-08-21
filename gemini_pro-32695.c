//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: surprised
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Let's define a structure to represent our fitness tracker data
typedef struct {
  int steps_taken;
  int calories_burned;
  int heart_rate;
  bool is_sleeping;
} fitness_tracker_data_t;

// Declare an array of our fitness tracker data
fitness_tracker_data_t fitness_tracker_data[1000];

// Initialize our fitness tracker data
void init_fitness_tracker_data() {
  for (int i = 0; i < 1000; i++) {
    fitness_tracker_data[i].steps_taken = 0;
    fitness_tracker_data[i].calories_burned = 0;
    fitness_tracker_data[i].heart_rate = 0;
    fitness_tracker_data[i].is_sleeping = false;
  }
}

// Simulate taking a step
void take_step() {
  // Get the current fitness tracker data
  fitness_tracker_data_t *data = &fitness_tracker_data[0];

  // Increment the steps taken
  data->steps_taken++;
}

// Simulate burning calories
void burn_calories() {
  // Get the current fitness tracker data
  fitness_tracker_data_t *data = &fitness_tracker_data[0];

  // Increment the calories burned
  data->calories_burned++;
}

// Simulate measuring heart rate
void measure_heart_rate() {
  // Get the current fitness tracker data
  fitness_tracker_data_t *data = &fitness_tracker_data[0];

  // Generate a random heart rate between 60 and 100 bpm
  data->heart_rate = rand() % 41 + 60;
}

// Simulate going to sleep
void go_to_sleep() {
  // Get the current fitness tracker data
  fitness_tracker_data_t *data = &fitness_tracker_data[0];

  // Set the is_sleeping flag to true
  data->is_sleeping = true;
}

// Simulate waking up
void wake_up() {
  // Get the current fitness tracker data
  fitness_tracker_data_t *data = &fitness_tracker_data[0];

  // Set the is_sleeping flag to false
  data->is_sleeping = false;
}

// Log the fitness tracker data to the console
void log_fitness_tracker_data() {
  for (int i = 0; i < 1000; i++) {
    fitness_tracker_data_t *data = &fitness_tracker_data[i];
    printf("Steps taken: %d\n", data->steps_taken);
    printf("Calories burned: %d\n", data->calories_burned);
    printf("Heart rate: %d bpm\n", data->heart_rate);
    printf("Is sleeping: %s\n", data->is_sleeping ? "Yes" : "No");
    printf("\n");
  }
}

// Generate a random number between min and max
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Main function
int main() {
  // Initialize the fitness tracker data
  init_fitness_tracker_data();

  // Simulate some fitness tracker activity
  for (int i = 0; i < 1000; i++) {
    int activity = rand_range(0, 3);

    switch (activity) {
      case 0:
        take_step();
        break;
      case 1:
        burn_calories();
        break;
      case 2:
        measure_heart_rate();
        break;
      case 3:
        if (rand_range(0, 1)) {
          go_to_sleep();
        } else {
          wake_up();
        }
        break;
    }
  }

  // Log the fitness tracker data to the console
  log_fitness_tracker_data();

  return 0;
}