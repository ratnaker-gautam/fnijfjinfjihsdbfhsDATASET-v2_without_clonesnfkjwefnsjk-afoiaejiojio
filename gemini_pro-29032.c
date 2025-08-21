//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the number of years to simulate
#define YEARS 100

// Define the probability of an alien invasion in any given year
#define PROBABILITY 0.0001

// Define the maximum number of aliens that can invade in any given year
#define MAX_ALIENS 100

// Define the minimum number of aliens that can invade in any given year
#define MIN_ALIENS 1

// Define the seed for the random number generator
#define SEED 42

// Declare the function to simulate an alien invasion
int simulate_invasion(int year);

// Declare the main function
int main() {
  // Initialize the random number generator
  srand(SEED);

  // Initialize the total number of aliens that have invaded
  int total_aliens = 0;

  // Simulate an alien invasion for each year
  for (int year = 0; year < YEARS; year++) {
    // Get the number of aliens that invaded in this year
    int aliens = simulate_invasion(year);

    // Add the number of aliens that invaded in this year to the total number of aliens that have invaded
    total_aliens += aliens;
  }

  // Print the total number of aliens that have invaded
  printf("The total number of aliens that have invaded Earth is %d.\n", total_aliens);

  return 0;
}

// Define the function to simulate an alien invasion
int simulate_invasion(int year) {
  // Calculate the probability of an alien invasion in this year
  double probability = PROBABILITY * year;

  // Generate a random number between 0 and 1
  double random_number = (double)rand() / (double)RAND_MAX;

  // If the random number is less than the probability of an alien invasion, then an alien invasion occurs
  if (random_number < probability) {
    // Generate a random number between the minimum and maximum number of aliens that can invade
    int aliens = MIN_ALIENS + rand() % (MAX_ALIENS - MIN_ALIENS + 1);

    // Return the number of aliens that invaded
    return aliens;
  }

  // Otherwise, no alien invasion occurs
  else {
    // Return 0
    return 0;
  }
}