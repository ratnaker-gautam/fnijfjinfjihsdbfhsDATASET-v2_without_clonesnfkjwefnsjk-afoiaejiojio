//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of an alien invasion
#define PROBABILITY_OF_ALIEN_INVASION 0.000001

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the maximum number of years to simulate
#define MAX_NUM_YEARS 100

// Define the array of years to simulate
int years[MAX_NUM_YEARS];

// Define the function to calculate the probability of an alien invasion
double calculate_probability_of_alien_invasion(int num_years) {
  double probability = 1.0;
  for (int i = 0; i < num_years; i++) {
    probability *= PROBABILITY_OF_ALIEN_INVASION;
  }
  return probability;
}

// Define the function to run the simulations
void run_simulations() {
  // Initialize the random number generator
  srand(time(NULL));

  // Run the simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Generate a random number between 0 and 1
    double random_number = (double)rand() / (double)RAND_MAX;

    // Check if the random number is less than the probability of an alien invasion
    if (random_number < PROBABILITY_OF_ALIEN_INVASION) {
      // Increment the number of years until the alien invasion
      years[i] = 1;
    } else {
      // Set the number of years until the alien invasion to 0
      years[i] = 0;
    }
  }
}

// Define the function to print the results of the simulations
void print_results() {
  // Calculate the average number of years until the alien invasion
  double average_num_years = 0.0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    average_num_years += years[i];
  }
  average_num_years /= NUM_SIMULATIONS;

  // Print the results
  printf("The average number of years until the alien invasion is %f.\n", average_num_years);
}

// Define the main function
int main() {
  // Run the simulations
  run_simulations();

  // Print the results
  print_results();

  return 0;
}