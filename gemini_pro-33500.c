//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the constants
#define MAX_YEARS 100          // Maximum number of years to simulate
#define MAX_ALIEN_CIVILIZATIONS 10000  // Maximum number of alien civilizations to simulate
#define CHANCE_OF_INVASION 0.001 // Chance of an alien civilization invading Earth in any given year
#define CHANCE_OF_DESTRUCTION 0.5 // Chance of Earth being destroyed in an alien invasion

// Define the data structures
typedef struct {
  int year;
  int num_alien_civilizations;
  int num_invasions;
  int num_destructions;
} SimulationData;

// Function to generate a random number between 0 and 1
double rand01() {
  return (double)rand() / (double)RAND_MAX;
}

// Function to simulate an alien invasion
SimulationData simulate_invasion(int num_years) {
  SimulationData data;
  data.year = 0;
  data.num_alien_civilizations = 0;
  data.num_invasions = 0;
  data.num_destructions = 0;

  // Simulate each year
  for (int i = 0; i < num_years; i++) {
    // Increment the year
    data.year++;

    // Generate a random number to determine if an alien civilization will emerge
    if (rand01() < CHANCE_OF_INVASION) {
      // Increment the number of alien civilizations
      data.num_alien_civilizations++;
    }

    // Generate a random number to determine if an alien civilization will invade Earth
    if (rand01() < CHANCE_OF_INVASION * data.num_alien_civilizations) {
      // Increment the number of invasions
      data.num_invasions++;

      // Generate a random number to determine if Earth will be destroyed in the invasion
      if (rand01() < CHANCE_OF_DESTRUCTION) {
        // Increment the number of destructions
        data.num_destructions++;
      }
    }
  }

  return data;
}

// Function to print the simulation results
void print_results(SimulationData data) {
  printf("Simulation results:\n");
  printf("Number of years simulated: %d\n", data.year);
  printf("Number of alien civilizations: %d\n", data.num_alien_civilizations);
  printf("Number of invasions: %d\n", data.num_invasions);
  printf("Number of destructions: %d\n", data.num_destructions);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the invasion
  SimulationData data = simulate_invasion(MAX_YEARS);

  // Print the results
  print_results(data);

  return 0;
}