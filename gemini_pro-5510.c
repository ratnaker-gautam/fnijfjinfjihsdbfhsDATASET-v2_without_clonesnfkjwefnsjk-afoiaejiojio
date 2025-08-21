//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the galaxy
#define GALAXY_SIZE 1000000
int galaxy[GALAXY_SIZE][GALAXY_SIZE];

// Initialize the alien invasion probability
#define ALIEN_INVASION_PROBABILITY 0.000001

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the galaxy
  for (int i = 0; i < GALAXY_SIZE; i++) {
    for (int j = 0; j < GALAXY_SIZE; j++) {
      galaxy[i][j] = 0;
    }
  }

  // Randomly place alien ships in the galaxy
  for (int i = 0; i < GALAXY_SIZE; i++) {
    for (int j = 0; j < GALAXY_SIZE; j++) {
      if (rand() < ALIEN_INVASION_PROBABILITY) {
        galaxy[i][j] = 1;
      }
    }
  }

  // Count the number of alien ships in the galaxy
  int num_alien_ships = 0;
  for (int i = 0; i < GALAXY_SIZE; i++) {
    for (int j = 0; j < GALAXY_SIZE; j++) {
      if (galaxy[i][j] == 1) {
        num_alien_ships++;
      }
    }
  }

  // Print the number of alien ships in the galaxy
  printf("The number of alien ships in the galaxy is: %d\n", num_alien_ships);

  // Calculate the probability of an alien invasion
  double invasion_probability = (double)num_alien_ships / (double)GALAXY_SIZE;
  printf("The probability of an alien invasion is: %.10f\n", invasion_probability);

  return 0;
}