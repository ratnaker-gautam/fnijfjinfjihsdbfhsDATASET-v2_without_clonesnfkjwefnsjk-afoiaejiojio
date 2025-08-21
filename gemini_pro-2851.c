//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants to represent the different states of the fitness tracker
#define STATE_IDLE 0
#define STATE_WALKING 1
#define STATE_RUNNING 2

// Constants to represent the different units of measurement
#define UNIT_STEPS 0
#define UNIT_DISTANCE 1
#define UNIT_CALORIES 2
#define UNIT_HEART_RATE 3

// Define the fitness tracker struct
typedef struct fitness_tracker {
  int state;
  int steps;
  int distance;
  int calories;
  int heart_rate;
  int unit;
} fitness_tracker;

// Function to initialize the fitness tracker
void fitness_tracker_init(fitness_tracker *tracker) {
  tracker->state = STATE_IDLE;
  tracker->steps = 0;
  tracker->distance = 0;
  tracker->calories = 0;
  tracker->heart_rate = 0;
  tracker->unit = UNIT_STEPS;
}

// Function to update the fitness tracker state
void fitness_tracker_update_state(fitness_tracker *tracker, int new_state) {
  tracker->state = new_state;
}

// Function to increment the fitness tracker steps
void fitness_tracker_increment_steps(fitness_tracker *tracker) {
  tracker->steps++;
}

// Function to increment the fitness tracker distance
void fitness_tracker_increment_distance(fitness_tracker *tracker) {
  tracker->distance++;
}

// Function to increment the fitness tracker calories
void fitness_tracker_increment_calories(fitness_tracker *tracker) {
  tracker->calories++;
}

// Function to increment the fitness tracker heart rate
void fitness_tracker_increment_heart_rate(fitness_tracker *tracker) {
  tracker->heart_rate++;
}

// Function to change the fitness tracker unit
void fitness_tracker_change_unit(fitness_tracker *tracker, int new_unit) {
  tracker->unit = new_unit;
}

// Function to get the fitness tracker steps
int fitness_tracker_get_steps(fitness_tracker *tracker) {
  return tracker->steps;
}

// Function to get the fitness tracker distance
int fitness_tracker_get_distance(fitness_tracker *tracker) {
  return tracker->distance;
}

// Function to get the fitness tracker calories
int fitness_tracker_get_calories(fitness_tracker *tracker) {
  return tracker->calories;
}

// Function to get the fitness tracker heart rate
int fitness_tracker_get_heart_rate(fitness_tracker *tracker) {
  return tracker->heart_rate;
}

// Function to get the fitness tracker unit
int fitness_tracker_get_unit(fitness_tracker *tracker) {
  return tracker->unit;
}

// Function to print the fitness tracker data
void fitness_tracker_print_data(fitness_tracker *tracker) {
  char *unit_str;
  switch (tracker->unit) {
    case UNIT_STEPS:
      unit_str = "steps";
      break;
    case UNIT_DISTANCE:
      unit_str = "km";
      break;
    case UNIT_CALORIES:
      unit_str = "kcal";
      break;
    case UNIT_HEART_RATE:
      unit_str = "bpm";
      break;
  }

  printf("Steps: %d %s\n", tracker->steps, unit_str);
  printf("Distance: %d %s\n", tracker->distance, unit_str);
  printf("Calories: %d %s\n", tracker->calories, unit_str);
  printf("Heart rate: %d %s\n", tracker->heart_rate, unit_str);
}

// Main function
int main() {
  // Initialize the fitness tracker
  fitness_tracker tracker;
  fitness_tracker_init(&tracker);

  // Start the fitness tracker
  fitness_tracker_update_state(&tracker, STATE_WALKING);

  // Simulate walking for 10 minutes
  for (int i = 0; i < 10; i++) {
    // Increment the steps
    fitness_tracker_increment_steps(&tracker);

    // Increment the distance
    fitness_tracker_increment_distance(&tracker);

    // Increment the calories
    fitness_tracker_increment_calories(&tracker);

    // Increment the heart rate
    fitness_tracker_increment_heart_rate(&tracker);

    // Sleep for 1 second
    sleep(1);
  }

  // Stop the fitness tracker
  fitness_tracker_update_state(&tracker, STATE_IDLE);

  // Print the fitness tracker data
  fitness_tracker_print_data(&tracker);

  return 0;
}