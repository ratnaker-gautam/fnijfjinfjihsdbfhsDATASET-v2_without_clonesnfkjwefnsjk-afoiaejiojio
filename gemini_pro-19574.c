//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the probability of an alien invasion on any given day
#define PROBABILITY_OF_ALIEN_INVASION 0.000001

// Define the maximum number of days to simulate
#define MAX_DAYS 1000

// Function to generate a random number between 0 and 1
double generate_random_number() {
  return (double)rand() / RAND_MAX;
}

// Function to simulate an alien invasion
int simulate_alien_invasion(int days) {
  // Initialize the number of alien invasions to 0
  int num_alien_invasions = 0;

  // Loop through each day
  for (int i = 0; i < days; i++) {
    // Generate a random number between 0 and 1
    double random_number = generate_random_number();

    // If the random number is less than the probability of an alien invasion, then an alien invasion occurs
    if (random_number < PROBABILITY_OF_ALIEN_INVASION) {
      num_alien_invasions++;
    }
  }

  // Return the number of alien invasions
  return num_alien_invasions;
}

// Function to calculate the average number of alien invasions over multiple simulations
double calculate_average_num_alien_invasions(int num_simulations, int days) {
  // Initialize the total number of alien invasions to 0
  int total_num_alien_invasions = 0;

  // Loop through each simulation
  for (int i = 0; i < num_simulations; i++) {
    // Simulate an alien invasion
    int num_alien_invasions = simulate_alien_invasion(days);

    // Add the number of alien invasions to the total number of alien invasions
    total_num_alien_invasions += num_alien_invasions;
  }

  // Calculate the average number of alien invasions
  double average_num_alien_invasions = (double)total_num_alien_invasions / num_simulations;

  // Return the average number of alien invasions
  return average_num_alien_invasions;
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Calculate the average number of alien invasions over multiple simulations
  double average_num_alien_invasions = calculate_average_num_alien_invasions(NUM_SIMULATIONS, MAX_DAYS);

  // Print the average number of alien invasions
  printf("The average number of alien invasions over %d simulations is %f.\n", NUM_SIMULATIONS, average_num_alien_invasions);

  return 0;
}