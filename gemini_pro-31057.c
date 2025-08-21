//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_PLANETS 100
#define NUM_ALIEN_RACES 10
#define MAX_INVASION_CHANCE 100

// Global variables
int planet_population[NUM_PLANETS];
int alien_race_population[NUM_ALIEN_RACES];
int invasion_chance[NUM_PLANETS][NUM_ALIEN_RACES];

// Function prototypes
void initialize();
void calculate_invasion_chance();
void print_results();

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the data
  initialize();

  // Calculate the invasion chance for each planet and alien race
  calculate_invasion_chance();

  // Print the results
  print_results();

  return 0;
}

// Initialize the data
void initialize() {
  // Initialize the planet population
  for (int i = 0; i < NUM_PLANETS; i++) {
    planet_population[i] = rand() % 1000000 + 1;
  }

  // Initialize the alien race population
  for (int i = 0; i < NUM_ALIEN_RACES; i++) {
    alien_race_population[i] = rand() % 100000 + 1;
  }

  // Initialize the invasion chance
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < NUM_ALIEN_RACES; j++) {
      invasion_chance[i][j] = rand() % MAX_INVASION_CHANCE + 1;
    }
  }
}

// Calculate the invasion chance for each planet and alien race
void calculate_invasion_chance() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < NUM_ALIEN_RACES; j++) {
      // Calculate the invasion chance based on the planet population, alien race population, and invasion chance
      invasion_chance[i][j] = (planet_population[i] / alien_race_population[j]) * invasion_chance[i][j];
    }
  }
}

// Print the results
void print_results() {
  // Print the header
  printf("Planet\tAlien Race\tInvasion Chance\n");

  // Print the results for each planet and alien race
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < NUM_ALIEN_RACES; j++) {
      printf("%d\t\t%d\t\t%d\n", i, j, invasion_chance[i][j]);
    }
  }
}