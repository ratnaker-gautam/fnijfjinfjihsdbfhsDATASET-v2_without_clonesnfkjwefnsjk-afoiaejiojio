//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: authentic
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Define the maximum number of steps per day
#define MAX_STEPS 10000

// Define the number of days to track
#define NUM_DAYS 7

// Create a struct to store the fitness data for each day
typedef struct {
  int steps;
  int distance;
  int calories;
} FitnessData;

// Create an array to store the fitness data for each day
FitnessData data[NUM_DAYS];

// Create a function to generate random fitness data
void generate_fitness_data() {
  for (int i = 0; i < NUM_DAYS; i++) {
    // Generate a random number of steps for the day
    data[i].steps = rand() % MAX_STEPS;

    // Calculate the distance traveled for the day
    data[i].distance = data[i].steps * 0.0005;

    // Calculate the calories burned for the day
    data[i].calories = data[i].steps * 0.05;
  }
}

// Create a function to print the fitness data for each day
void print_fitness_data() {
  printf("Fitness Data:\n");
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("Day %d:\n", i + 1);
    printf("  Steps: %d\n", data[i].steps);
    printf("  Distance: %.2f miles\n", data[i].distance);
    printf("  Calories: %d\n", data[i].calories);
  }
}

// Create a function to main
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate random fitness data
  generate_fitness_data();

  // Print the fitness data
  print_fitness_data();

  return 0;
}