//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the probability of an alien invasion
#define INVASION_PROBABILITY 0.000001

// Define the number of years to simulate
#define NUM_YEARS 1000000

// Define the number of simulations to run
#define NUM_SIMULATIONS 10000

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the total number of invasions
  int total_invasions = 0;

  // Run the simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Initialize the number of invasions in this simulation
    int num_invasions = 0;

    // Simulate the years
    for (int j = 0; j < NUM_YEARS; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the invasion probability, then an invasion occurs
      if (r < INVASION_PROBABILITY) {
        num_invasions++;
      }
    }

    // Add the number of invasions in this simulation to the total number of invasions
    total_invasions += num_invasions;
  }

  // Calculate the average number of invasions per simulation
  double avg_invasions = (double)total_invasions / (double)NUM_SIMULATIONS;

  // Print the average number of invasions per simulation
  printf("Average number of invasions per simulation: %f\n", avg_invasions);

  return 0;
}