//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of years to simulate
#define NUM_YEARS 100

// Define the probability of an alien invasion in any given year
#define PROB_INVASION 0.0001

// Define the number of simulations to run
#define NUM_SIMULATIONS 10000

// Function to generate a random number between 0 and 1
double rand01() {
  return (double)rand() / RAND_MAX;
}

// Function to simulate an alien invasion
int simulate_invasion() {
  // Generate a random number between 0 and 1
  double r = rand01();

  // If the random number is less than the probability of invasion, then an invasion occurs
  if (r < PROB_INVASION) {
    return 1;
  } else {
    return 0;
  }
}

// Function to run a simulation
int run_simulation() {
  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Simulate an alien invasion for each year
  for (int i = 0; i < NUM_YEARS; i++) {
    // If an invasion occurs, increment the number of invasions
    if (simulate_invasion()) {
      num_invasions++;
    }
  }

  // Return the number of invasions
  return num_invasions;
}

// Function to calculate the average number of invasions
double calculate_average_invasions() {
  // Initialize the total number of invasions to 0
  int total_invasions = 0;

  // Run a simulation for each simulation
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Add the number of invasions from the simulation to the total number of invasions
    total_invasions += run_simulation();
  }

  // Calculate the average number of invasions
  double average_invasions = (double)total_invasions / NUM_SIMULATIONS;

  // Return the average number of invasions
  return average_invasions;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Calculate the average number of invasions
  double average_invasions = calculate_average_invasions();

  // Print the average number of invasions
  printf("The average number of alien invasions over %d years is %f.\n", NUM_YEARS, average_invasions);

  return 0;
}