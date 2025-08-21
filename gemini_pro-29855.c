//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: relaxed
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded.
#define MAX_STEPS 10000

// Define the minimum number of steps that can be recorded.
#define MIN_STEPS 0

// Define the maximum number of calories that can be recorded.
#define MAX_CALORIES 1000

// Define the minimum number of calories that can be recorded.
#define MIN_CALORIES 0

// Define the maximum number of minutes that can be recorded.
#define MAX_MINUTES 60

// Define the minimum number of minutes that can be recorded.
#define MIN_MINUTES 0

// Define the maximum number of seconds that can be recorded.
#define MAX_SECONDS 60

// Define the minimum number of seconds that can be recorded.
#define MIN_SECONDS 0

// Define the maximum number of heart rate measurements that can be recorded.
#define MAX_HEART_RATE_MEASUREMENTS 100

// Define the minimum number of heart rate measurements that can be recorded.
#define MIN_HEART_RATE_MEASUREMENTS 0

// Define the maximum heart rate that can be recorded.
#define MAX_HEART_RATE 220

// Define the minimum heart rate that can be recorded.
#define MIN_HEART_RATE 40

// Define the structure that will be used to store the fitness data.
typedef struct fitness_data {
  int steps;
  int calories;
  int minutes;
  int seconds;
  int heart_rate_measurements[MAX_HEART_RATE_MEASUREMENTS];
} fitness_data_t;

// Define the function that will be used to generate a random fitness data set.
fitness_data_t generate_fitness_data(void) {
  // Create a new fitness data structure.
  fitness_data_t fitness_data;

  // Generate a random number of steps.
  fitness_data.steps = rand() % (MAX_STEPS - MIN_STEPS + 1) + MIN_STEPS;

  // Generate a random number of calories.
  fitness_data.calories = rand() % (MAX_CALORIES - MIN_CALORIES + 1) + MIN_CALORIES;

  // Generate a random number of minutes.
  fitness_data.minutes = rand() % (MAX_MINUTES - MIN_MINUTES + 1) + MIN_MINUTES;

  // Generate a random number of seconds.
  fitness_data.seconds = rand() % (MAX_SECONDS - MIN_SECONDS + 1) + MIN_SECONDS;

  // Generate a random number of heart rate measurements.
  int num_heart_rate_measurements = rand() % (MAX_HEART_RATE_MEASUREMENTS - MIN_HEART_RATE_MEASUREMENTS + 1) + MIN_HEART_RATE_MEASUREMENTS;

  // Generate a random heart rate for each measurement.
  for (int i = 0; i < num_heart_rate_measurements; i++) {
    fitness_data.heart_rate_measurements[i] = rand() % (MAX_HEART_RATE - MIN_HEART_RATE + 1) + MIN_HEART_RATE;
  }

  // Return the fitness data structure.
  return fitness_data;
}

// Define the function that will be used to print the fitness data.
void print_fitness_data(fitness_data_t fitness_data) {
  // Print the steps.
  printf("Steps: %d\n", fitness_data.steps);

  // Print the calories.
  printf("Calories: %d\n", fitness_data.calories);

  // Print the minutes.
  printf("Minutes: %d\n", fitness_data.minutes);

  // Print the seconds.
  printf("Seconds: %d\n", fitness_data.seconds);

  // Print the heart rate measurements.
  printf("Heart rate measurements: ");
  for (int i = 0; i < MAX_HEART_RATE_MEASUREMENTS; i++) {
    printf("%d ", fitness_data.heart_rate_measurements[i]);
  }
  printf("\n");
}

// Define the main function.
int main(void) {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate a random fitness data set.
  fitness_data_t fitness_data = generate_fitness_data();

  // Print the fitness data.
  print_fitness_data(fitness_data);

  return 0;
}