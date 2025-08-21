//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 100
#define NUM_INHABITANTS 99
#define NUM_YEARS 50
#define NUM_DAYS 365
#define PROBABILITY_OF_INHABITANT_BEING_ABDUCTED 0.001
#define PROBABILITY_OF_ALIEN_INVADING 0.00001
#define PROBABILITY_OF_ALIEN_INVADING_IF_INHABITANT_WAS_ABDUCTED 0.000001

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create the arrays to store the data.
  int aliens[NUM_ALIENS];
  int inhabitants[NUM_INHABITANTS];
  int years[NUM_YEARS];
  int days[NUM_DAYS];

  // Initialize the arrays.
  for (int i = 0; i < NUM_ALIENS; i++) {
    aliens[i] = 0;
  }
  for (int i = 0; i < NUM_INHABITANTS; i++) {
    inhabitants[i] = 0;
  }
  for (int i = 0; i < NUM_YEARS; i++) {
    years[i] = 0;
  }
  for (int i = 0; i < NUM_DAYS; i++) {
    days[i] = 0;
  }

  // Simulate the alien invasion.
  for (int year = 0; year < NUM_YEARS; year++) {
    for (int day = 0; day < NUM_DAYS; day++) {
      // Check if an alien invades.
      if (rand() < PROBABILITY_OF_ALIEN_INVADING) {
        aliens[year] += 1;
      }
      // Check if an inhabitant is abducted.
      for (int inhabitant = 0; inhabitant < NUM_INHABITANTS; inhabitant++) {
        if (rand() < PROBABILITY_OF_INHABITANT_BEING_ABDUCTED) {
          inhabitants[inhabitant] += 1;
          // Check if the alien invades if an inhabitant was abducted.
          if (rand() < PROBABILITY_OF_ALIEN_INVADING_IF_INHABITANT_WAS_ABDUCTED) {
            aliens[year] += 1;
          }
        }
      }
    }
  }

  // Print the results.
  for (int year = 0; year < NUM_YEARS; year++) {
    printf("Year %d: %d aliens invaded.\n", year, aliens[year]);
  }
  for (int inhabitant = 0; inhabitant < NUM_INHABITANTS; inhabitant++) {
    printf("Inhabitant %d: %d times abducted.\n", inhabitant, inhabitants[inhabitant]);
  }

  return 0;
}