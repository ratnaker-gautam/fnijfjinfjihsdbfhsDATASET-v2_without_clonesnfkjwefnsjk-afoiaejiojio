//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of an alien invasion
#define PROBABILITY_OF_INVASION 0.00000001

// Define the number of simulations to run
#define NUMBER_OF_SIMULATIONS 1000000

// Initialize the random number generator
void init_random() {
  srand(time(NULL));
}

// Generate a random number between 0 and 1
double random_double() {
  return (double)rand() / (double)RAND_MAX;
}

// Simulate an alien invasion
int simulate_invasion() {
  // Generate a random number to determine if an invasion will occur
  double r = random_double();

  // Return 1 if an invasion occurs, 0 otherwise
  return r < PROBABILITY_OF_INVASION;
}

// Run the simulations
int main() {
  // Initialize the random number generator
  init_random();

  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Run the simulations
  for (int i = 0; i < NUMBER_OF_SIMULATIONS; i++) {
    // Simulate an invasion
    if (simulate_invasion()) {
      // Increment the number of invasions
      num_invasions++;
    }
  }

  // Calculate the probability of an invasion
  double probability_of_invasion = (double)num_invasions / (double)NUMBER_OF_SIMULATIONS;

  // Print the results
  printf("Probability of an alien invasion: %f\n", probability_of_invasion);

  return 0;
}