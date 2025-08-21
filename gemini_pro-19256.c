//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the galaxy
#define GALAXY_SIZE 100

// Define the number of planets in the galaxy
#define NUM_PLANETS 10

// Define the structure of a planet
typedef struct {
  char name[20];
  int size;
  int population;
  int resources;
} planet_t;

// Create a random galaxy
planet_t galaxy[GALAXY_SIZE][GALAXY_SIZE];

void generate_galaxy() {
  // Set the random seed
  srand(time(NULL));

  // Generate the planets
  for (int i = 0; i < GALAXY_SIZE; i++) {
    for (int j = 0; j < GALAXY_SIZE; j++) {
      // Generate the planet's name
      sprintf(galaxy[i][j].name, "Planet %d-%d", i, j);

      // Generate the planet's size
      galaxy[i][j].size = rand() % 100;

      // Generate the planet's population
      galaxy[i][j].population = rand() % 1000000;

      // Generate the planet's resources
      galaxy[i][j].resources = rand() % 10000;
    }
  }
}

// Print the galaxy
void print_galaxy() {
  for (int i = 0; i < GALAXY_SIZE; i++) {
    for (int j = 0; j < GALAXY_SIZE; j++) {
      printf("%s: %d, %d, %d\n", galaxy[i][j].name, galaxy[i][j].size, galaxy[i][j].population, galaxy[i][j].resources);
    }
  }
}

int main() {
  // Generate the galaxy
  generate_galaxy();

  // Print the galaxy
  print_galaxy();

  return 0;
}