//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Claude Shannon
// Claude Shannon's Fitness Tracker

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_STEPS 10000
#define MAX_DISTANCE 10000
#define MAX_CALORIES 1000

// Data structures
typedef struct {
  int steps;
  double distance;
  double calories;
} fitness_data_t;

// Prototypes
fitness_data_t generate_fitness_data(void);
void print_fitness_data(fitness_data_t data);

// Main function
int main(void) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate fitness data
  fitness_data_t data = generate_fitness_data();

  // Print fitness data
  print_fitness_data(data);

  return 0;
}

// Generate fitness data
fitness_data_t generate_fitness_data(void) {
  // Generate random steps
  int steps = rand() % MAX_STEPS;

  // Generate random distance
  double distance = (double)steps * 0.01;

  // Generate random calories
  double calories = (double)steps * 0.05;

  // Return fitness data
  fitness_data_t data = {steps, distance, calories};
  return data;
}

// Print fitness data
void print_fitness_data(fitness_data_t data) {
  // Print steps
  printf("Steps: %d\n", data.steps);

  // Print distance
  printf("Distance: %.2f km\n", data.distance);

  // Print calories
  printf("Calories: %.2f kcal\n", data.calories);
}