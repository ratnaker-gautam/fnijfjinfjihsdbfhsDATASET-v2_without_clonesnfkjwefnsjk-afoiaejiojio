//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion in the next 100 years.
#define ALIEN_INVASION_PROBABILITY 0.000001

// Define the number of simulations to run.
#define NUM_SIMULATIONS 1000000

// Define the maximum number of years an alien invasion can take to occur.
#define MAX_INVASION_TIME 100

// Define the minimum number of years an alien invasion can take to occur.
#define MIN_INVASION_TIME 1

// Define the function that simulates an alien invasion.
int simulate_invasion() {
  // Generate a random number between 0 and 1.
  double r = (double)rand() / (double)RAND_MAX;

  // If the random number is less than the alien invasion probability, then an invasion occurs.
  if (r < ALIEN_INVASION_PROBABILITY) {
    return 1;
  } else {
    return 0;
  }
}

// Define the function that calculates the average invasion time.
double calculate_average_invasion_time(int *invasion_times, int num_invasions) {
  // Calculate the total invasion time.
  int total_invasion_time = 0;
  for (int i = 0; i < num_invasions; i++) {
    total_invasion_time += invasion_times[i];
  }

  // Calculate the average invasion time.
  double average_invasion_time = (double)total_invasion_time / (double)num_invasions;

  // Return the average invasion time.
  return average_invasion_time;
}

// Define the main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create an array to store the invasion times.
  int invasion_times[NUM_SIMULATIONS];

  // Simulate an alien invasion for each simulation.
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an invasion.
    int invasion_time = simulate_invasion();

    // If an invasion occurred, then store the invasion time.
    if (invasion_time > 0) {
      invasion_times[i] = invasion_time;
    }
  }

  // Calculate the number of invasions.
  int num_invasions = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    if (invasion_times[i] > 0) {
      num_invasions++;
    }
  }

  // Calculate the average invasion time.
  double average_invasion_time = calculate_average_invasion_time(invasion_times, num_invasions);

  // Print the results.
  printf("The probability of an alien invasion in the next 100 years is %f.\n", ALIEN_INVASION_PROBABILITY);
  printf("The number of simulations run was %d.\n", NUM_SIMULATIONS);
  printf("The number of invasions that occurred was %d.\n", num_invasions);
  printf("The average invasion time was %f years.\n", average_invasion_time);

  return 0;
}