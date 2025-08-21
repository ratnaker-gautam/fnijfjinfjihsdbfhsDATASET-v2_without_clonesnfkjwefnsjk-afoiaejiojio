//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the parameters of the simulation
#define NUM_SIMULATIONS 1000000
#define NUM_ALIENS 100
#define PLANET_SIZE 1000

// Define the probability of an alien invasion
#define INVASION_PROBABILITY 0.01

// Define the function to simulate an alien invasion
int simulate_invasion() {
  // Initialize the simulation
  int aliens_landed = 0;
  for (int i = 0; i < NUM_ALIENS; i++) {
    // Generate a random number to determine if the alien will land
    double rand_num = (double)rand() / (double)RAND_MAX;
    if (rand_num < INVASION_PROBABILITY) {
      aliens_landed++;
    }
  }

  // Return the number of aliens that landed
  return aliens_landed;
}

// Define the main function
int main() {
  // Initialize the simulation results
  int num_invasions = 0;

  // Run the simulation multiple times
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an alien invasion
    int aliens_landed = simulate_invasion();

    // Check if the invasion was successful
    if (aliens_landed > 0) {
      num_invasions++;
    }
  }

  // Calculate the probability of an alien invasion
  double invasion_probability = (double)num_invasions / (double)NUM_SIMULATIONS;

  // Print the simulation results
  printf("Number of simulations: %d\n", NUM_SIMULATIONS);
  printf("Number of successful invasions: %d\n", num_invasions);
  printf("Probability of an alien invasion: %f\n", invasion_probability);

  return 0;
}