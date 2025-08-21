//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the number of years to simulate
#define NUM_YEARS 100

// Define the probability of an alien invasion in any given year
#define INVASION_PROBABILITY 0.001

// Define the number of simulations to run
#define NUM_SIMULATIONS 10000

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the variables to store the simulation results
  int num_invasions = 0;
  int num_no_invasions = 0;

  // Run the simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Initialize the variables to store the results of this simulation
    int invasion_this_year = 0;

    // Simulate the years
    for (int j = 0; j < NUM_YEARS; j++) {
      // Check if an alien invasion occurs this year
      if ((double)rand() / RAND_MAX < INVASION_PROBABILITY) {
        invasion_this_year = 1;
        break;
      }
    }

    // Increment the appropriate counter
    if (invasion_this_year) {
      num_invasions++;
    } else {
      num_no_invasions++;
    }
  }

  // Calculate the probability of an alien invasion
  double invasion_probability = (double)num_invasions / (double)(num_invasions + num_no_invasions);

  // Print the results
  printf("The probability of an alien invasion is %f%%\n", invasion_probability * 100);

  return 0;
}