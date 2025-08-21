//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the number of planets in the universe
#define NUM_PLANETS 1000000000000000000

// Define the number of years in the universe
#define NUM_YEARS 13800000000

// Define the probability of an alien invasion
#define PROBABILITY_OF_INVASION 0.000000001

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the function to calculate the probability of an alien invasion
double calculate_probability_of_invasion(int num_planets, int num_years, double probability_of_invasion) {
  // Calculate the total number of possible invasions
  double total_num_invasions = num_planets * num_years * probability_of_invasion;

  // Calculate the probability of at least one invasion
  double probability_of_at_least_one_invasion = 1 - pow(1 - probability_of_invasion, total_num_invasions);

  // Return the probability of at least one invasion
  return probability_of_at_least_one_invasion;
}

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Run the simulations
  int num_invasions = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Generate a random number of planets
    int num_planets = rand() % NUM_PLANETS + 1;

    // Generate a random number of years
    int num_years = rand() % NUM_YEARS + 1;

    // Calculate the probability of an alien invasion
    double probability_of_invasion = calculate_probability_of_invasion(num_planets, num_years, PROBABILITY_OF_INVASION);

    // Generate a random number to determine if an invasion occurred
    double random_number = (double)rand() / (double)RAND_MAX;

    // If the random number is less than the probability of invasion, then an invasion occurred
    if (random_number < probability_of_invasion) {
      num_invasions++;
    }
  }

  // Calculate the average number of invasions
  double average_num_invasions = (double)num_invasions / (double)NUM_SIMULATIONS;

  // Print the average number of invasions
  printf("The average number of alien invasions is: %f\n", average_num_invasions);

  return 0;
}