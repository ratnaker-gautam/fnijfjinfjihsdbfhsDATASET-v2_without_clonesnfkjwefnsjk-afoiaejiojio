//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion
#define ALIEN_INVASION_PROBABILITY 0.000001

// Define the number of years to simulate
#define YEARS_TO_SIMULATE 10000

// Define the maximum number of aliens that can invade in a year
#define MAX_ALIENS_PER_YEAR 1000000

// Define the minimum number of aliens that can invade in a year
#define MIN_ALIENS_PER_YEAR 1000

// Generate a random number between 0 and 1
double generate_random_number() {
  return (double)rand() / (double)RAND_MAX;
}

// Simulate an alien invasion for a single year
int simulate_alien_invasion_for_year(int year) {
  // Generate a random number to determine if an alien invasion will occur
  double random_number = generate_random_number();

  // If the random number is less than the alien invasion probability, then an invasion will occur
  if (random_number < ALIEN_INVASION_PROBABILITY) {
    // Generate a random number to determine the number of aliens that will invade
    int num_aliens = (int)(generate_random_number() * (MAX_ALIENS_PER_YEAR - MIN_ALIENS_PER_YEAR)) + MIN_ALIENS_PER_YEAR;

    // Print the number of aliens that invaded
    printf("Year %d: %d aliens invaded.\n", year, num_aliens);

    // Return the number of aliens that invaded
    return num_aliens;
  } else {
    // No invasion occurred, so return 0
    return 0;
  }
}

// Simulate alien invasions for a specified number of years
int main() {
  // Initialize the total number of aliens that have invaded to 0
  int total_aliens_invaded = 0;

  // Simulate alien invasions for the specified number of years
  for (int year = 1; year <= YEARS_TO_SIMULATE; year++) {
    // Simulate an alien invasion for the current year
    int num_aliens_invaded = simulate_alien_invasion_for_year(year);

    // Add the number of aliens that invaded in the current year to the total number of aliens that have invaded
    total_aliens_invaded += num_aliens_invaded;
  }

  // Print the total number of aliens that have invaded
  printf("Total aliens invaded: %d\n", total_aliens_invaded);

  return 0;
}