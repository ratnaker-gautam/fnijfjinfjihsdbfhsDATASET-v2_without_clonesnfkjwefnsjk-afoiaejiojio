//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of years to simulate
#define NUM_YEARS 100

// Define the probability of an alien invasion in any given year
#define PROBABILITY_OF_INVASION 0.00001

// Define the minimum number of years between alien invasions
#define MIN_YEARS_BETWEEN_INVASIONS 10

// Define the maximum number of years between alien invasions
#define MAX_YEARS_BETWEEN_INVASIONS 100

// Define the number of times to run the simulation
#define NUM_SIMULATIONS 10000

// Function to generate a random number between two values
int random_range(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Function to simulate an alien invasion
int simulate_invasion() {
  // Initialize the number of years since the last invasion to 0
  int years_since_last_invasion = 0;

  // Loop until an invasion occurs
  while (1) {
    // Increment the number of years since the last invasion
    years_since_last_invasion++;

    // Check if the probability of an invasion is greater than the random number
    if ((double)rand() / RAND_MAX < PROBABILITY_OF_INVASION) {
      // If so, return the number of years since the last invasion
      return years_since_last_invasion;
    }
  }
}

// Function to run the simulation multiple times and calculate the average number of years between invasions
int simulate_multiple_invasions() {
  // Initialize the total number of years between invasions to 0
  int total_years_between_invasions = 0;

  // Loop through the number of simulations
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an alien invasion
    int years_between_invasions = simulate_invasion();

    // Add the number of years between invasions to the total
    total_years_between_invasions += years_between_invasions;
  }

  // Calculate the average number of years between invasions
  return total_years_between_invasions / NUM_SIMULATIONS;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate multiple alien invasions and calculate the average number of years between invasions
  int average_years_between_invasions = simulate_multiple_invasions();

  // Print the average number of years between invasions
  printf("The average number of years between alien invasions is %d.\n", average_years_between_invasions);

  return 0;
}