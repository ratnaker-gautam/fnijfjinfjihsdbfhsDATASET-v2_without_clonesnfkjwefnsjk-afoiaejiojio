//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Create a struct to represent a fitness tracker
typedef struct {
  int steps;
  int heart_rate;
  int calories_burned;
  time_t timestamp;
} fitness_tracker;

// Create a function to generate a random fitness tracker reading
fitness_tracker generate_random_reading() {
  fitness_tracker reading;

  // Generate a random number of steps between 0 and 10,000
  reading.steps = rand() % 10000;

  // Generate a random heart rate between 60 and 100 beats per minute
  reading.heart_rate = rand() % 41 + 60;

  // Generate a random number of calories burned between 0 and 500
  reading.calories_burned = rand() % 500;

  // Generate a random timestamp
  reading.timestamp = time(NULL);

  return reading;
}

// Create a function to print a fitness tracker reading
void print_reading(fitness_tracker reading) {
  printf("Steps: %d\n", reading.steps);
  printf("Heart Rate: %d bpm\n", reading.heart_rate);
  printf("Calories Burned: %d\n", reading.calories_burned);
  printf("Timestamp: %s\n", ctime(&reading.timestamp));
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random fitness tracker reading
  fitness_tracker reading = generate_random_reading();

  // Print the fitness tracker reading
  print_reading(reading);

  return 0;
}