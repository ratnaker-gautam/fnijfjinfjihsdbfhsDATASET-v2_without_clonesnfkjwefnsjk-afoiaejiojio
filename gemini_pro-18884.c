//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability ranges for each factor
#define PROB_RANGE_DISTANCE 0.1
#define PROB_RANGE_TEMPERATURE 0.2
#define PROB_RANGE_ATMOSPHERE 0.3
#define PROB_RANGE_RESOURCES 0.4

// Define the minimum and maximum values for each factor
#define MIN_DISTANCE 100
#define MAX_DISTANCE 1000
#define MIN_TEMPERATURE -100
#define MAX_TEMPERATURE 100
#define MIN_ATMOSPHERE 0.1
#define MAX_ATMOSPHERE 1.0
#define MIN_RESOURCES 0.1
#define MAX_RESOURCES 1.0

// Define the number of simulations to run
#define NUM_SIMULATIONS 100000

// Generate a random number between 0 and 1
double rand_01() {
  return (double)rand() / (double)RAND_MAX;
}

// Generate a random number between min and max
double rand_range(double min, double max) {
  return min + (max - min) * rand_01();
}

// Calculate the probability of an alien invasion given the distance, temperature, atmosphere, and resources
double calc_invasion_probability(double distance, double temperature, double atmosphere, double resources) {
  // Calculate the probability for each factor
  double prob_distance = 1.0 - (distance - MIN_DISTANCE) / (MAX_DISTANCE - MIN_DISTANCE);
  double prob_temperature = 1.0 - (temperature - MIN_TEMPERATURE) / (MAX_TEMPERATURE - MIN_TEMPERATURE);
  double prob_atmosphere = 1.0 - (atmosphere - MIN_ATMOSPHERE) / (MAX_ATMOSPHERE - MIN_ATMOSPHERE);
  double prob_resources = 1.0 - (resources - MIN_RESOURCES) / (MAX_RESOURCES - MIN_RESOURCES);

  // Calculate the overall probability
  double prob_invasion = prob_distance * prob_temperature * prob_atmosphere * prob_resources;

  return prob_invasion;
}

// Run a simulation of alien invasions
void simulate_invasions() {
  // Initialize the simulation data
  int num_invasions = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Generate random values for each factor
    double distance = rand_range(MIN_DISTANCE, MAX_DISTANCE);
    double temperature = rand_range(MIN_TEMPERATURE, MAX_TEMPERATURE);
    double atmosphere = rand_range(MIN_ATMOSPHERE, MAX_ATMOSPHERE);
    double resources = rand_range(MIN_RESOURCES, MAX_RESOURCES);

    // Calculate the probability of an alien invasion
    double prob_invasion = calc_invasion_probability(distance, temperature, atmosphere, resources);

    // Check if an invasion occurs
    if (prob_invasion > rand_01()) {
      num_invasions++;
    }
  }

  // Print the simulation results
  printf("Simulated %d alien invasions out of %d simulations.\n", num_invasions, NUM_SIMULATIONS);
  printf("The probability of an alien invasion is %f.\n", (double)num_invasions / (double)NUM_SIMULATIONS);
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Run the simulation
  simulate_invasions();

  return 0;
}