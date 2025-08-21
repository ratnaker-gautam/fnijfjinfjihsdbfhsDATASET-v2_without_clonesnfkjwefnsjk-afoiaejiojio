//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion as a constant
#define ALIEN_INVASION_PROBABILITY 0.000000001

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the maximum number of alien invasions to simulate
#define MAX_NUM_INVASIONS 10

// Function to simulate an alien invasion
int simulate_alien_invasion() {
  // Generate a random number between 0 and 1
  double random_number = (double)rand() / (double)RAND_MAX;

  // Return 1 if the random number is less than the probability of an alien invasion, 0 otherwise
  return random_number < ALIEN_INVASION_PROBABILITY;
}

// Function to run the simulations
int run_simulations() {
  // Initialize the number of alien invasions to 0
  int num_invasions = 0;

  // Run the simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an alien invasion
    int invasion = simulate_alien_invasion();

    // Increment the number of alien invasions if an invasion occurred
    if (invasion) {
      num_invasions++;
    }
  }

  // Return the number of alien invasions
  return num_invasions;
}

// Function to calculate the probability of an alien invasion
double calculate_alien_invasion_probability() {
  // Run the simulations
  int num_invasions = run_simulations();

  // Calculate the probability of an alien invasion
  double probability = (double)num_invasions / (double)NUM_SIMULATIONS;

  // Return the probability
  return probability;
}

// Function to print the results
void print_results(double probability) {
  // Print the probability of an alien invasion
  printf("The probability of an alien invasion is: %f\n", probability);

  // Print the number of simulations run
  printf("Number of simulations run: %d\n", NUM_SIMULATIONS);

  // Print the maximum number of alien invasions simulated
  printf("Maximum number of alien invasions simulated: %d\n", MAX_NUM_INVASIONS);
}

// Main function
int main() {
  // Calculate the probability of an alien invasion
  double probability = calculate_alien_invasion_probability();

  // Print the results
  print_results(probability);

  return 0;
}