//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of years to simulate
#define YEARS 10000

// Define the probability of an alien invasion in any given year
#define P_INVASION 0.000001

// Define the probability of an alien invasion in any given year, given that there was an invasion in the previous year
#define P_INVASION_GIVEN_INVASION 0.01

// Define the probability of an alien invasion in any given year, given that there was not an invasion in the previous year
#define P_INVASION_GIVEN_NO_INVASION 0.0000001

// Function to generate a random number between 0 and 1
double rand01() {
  return (double)rand() / (double)RAND_MAX;
}

// Function to simulate an alien invasion
int simulate_invasion() {
  // Initialize the number of years with an invasion to 0
  int num_years_with_invasion = 0;

  // Loop through the years
  for (int i = 0; i < YEARS; i++) {
    // If there was an invasion in the previous year, then the probability of an invasion in the current year is P_INVASION_GIVEN_INVASION
    if (num_years_with_invasion > 0) {
      if (rand01() < P_INVASION_GIVEN_INVASION) {
        num_years_with_invasion++;
      }
    }
    // Otherwise, the probability of an invasion in the current year is P_INVASION_GIVEN_NO_INVASION
    else {
      if (rand01() < P_INVASION_GIVEN_NO_INVASION) {
        num_years_with_invasion++;
      }
    }
  }

  // Return the number of years with an invasion
  return num_years_with_invasion;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate an alien invasion
  int num_years_with_invasion = simulate_invasion();

  // Print the number of years with an invasion
  printf("The number of years with an invasion is: %d\n", num_years_with_invasion);

  // Return 0
  return 0;
}