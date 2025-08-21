//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of an alien invasion as a percentage
#define ALIEN_INVASION_PROBABILITY 0.01

// Define the number of simulations to run
#define NUM_SIMULATIONS 10000

// Function to simulate an alien invasion
int simulate_alien_invasion() {
  // Generate a random number between 0 and 1
  double random_number = (double)rand() / (double)RAND_MAX;

  // Return 1 if the random number is less than the alien invasion probability, otherwise return 0
  return random_number < ALIEN_INVASION_PROBABILITY;
}

// Function to run the simulations and calculate the probability of an alien invasion
double calculate_alien_invasion_probability() {
  // Initialize the number of alien invasions to 0
  int num_alien_invasions = 0;

  // Run the simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an alien invasion
    num_alien_invasions += simulate_alien_invasion();
  }

  // Calculate the probability of an alien invasion
  double alien_invasion_probability = (double)num_alien_invasions / (double)NUM_SIMULATIONS;

  // Return the probability of an alien invasion
  return alien_invasion_probability;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Calculate the probability of an alien invasion
  double alien_invasion_probability = calculate_alien_invasion_probability();

  // Print the probability of an alien invasion
  printf("The probability of an alien invasion is: %.2f%%\n", alien_invasion_probability * 100);

  // Return 0 to indicate success
  return 0;
}