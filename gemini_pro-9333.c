//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of alien invasion
#define PROBABILITY_OF_INVASION 0.000001

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the maximum number of years to simulate
#define MAX_YEARS 100

// Function to simulate an alien invasion
int simulate_invasion() {
  // Generate a random number between 0 and 1
  double random_number = (double)rand() / (double)RAND_MAX;

  // If the random number is less than the probability of invasion, then an invasion occurs
  if (random_number < PROBABILITY_OF_INVASION) {
    return 1;
  } else {
    return 0;
  }
}

// Function to run the simulation
int main() {
  // Set the random seed
  srand(time(NULL));

  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Run the simulation for the specified number of simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an alien invasion
    int invasion_occurred = simulate_invasion();

    // If an invasion occurred, increment the number of invasions
    if (invasion_occurred) {
      num_invasions++;
    }
  }

  // Calculate the probability of alien invasion
  double probability_of_invasion = (double)num_invasions / (double)NUM_SIMULATIONS;

  // Print the results
  printf("Probability of alien invasion: %f\n", probability_of_invasion);

  return 0;
}