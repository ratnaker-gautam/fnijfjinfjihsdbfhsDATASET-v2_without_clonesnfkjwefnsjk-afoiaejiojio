//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion
#define ALIEN_INVASION_PROBABILITY 0.000001

// Define the number of years to simulate
#define YEARS_TO_SIMULATE 1000000

// Define the maximum number of aliens to invade in a single year
#define MAX_ALIENS_PER_YEAR 1000000

// Define the minimum age of an alien invader
#define MIN_ALIEN_INVADER_AGE 18

// Define the maximum age of an alien invader
#define MAX_ALIEN_INVADER_AGE 100

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the variables
  int years = 0;
  int aliens = 0;
  int totalAliens = 0;

  // Simulate the invasion
  while (years < YEARS_TO_SIMULATE) {
    // Calculate the probability of an alien invasion in this year
    double probability = ALIEN_INVASION_PROBABILITY;

    // Generate a random number between 0 and 1
    double randomNumber = (double)rand() / (double)RAND_MAX;

    // If the random number is less than the probability, then an alien invasion occurs
    if (randomNumber < probability) {
      // Generate a random number of aliens to invade
      aliens = rand() % MAX_ALIENS_PER_YEAR + 1;

      // Increment the total number of aliens
      totalAliens += aliens;

      // Print the number of aliens that invaded in this year
      printf("Year %d: %d aliens invaded.\n", years, aliens);
    }

    // Increment the year
    years++;
  }

  // Print the total number of aliens that invaded
  printf("Total aliens invaded: %d.\n", totalAliens);

  // Return 0 to indicate success
  return 0;
}