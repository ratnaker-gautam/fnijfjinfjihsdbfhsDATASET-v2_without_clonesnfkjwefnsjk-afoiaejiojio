//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the parameters of the simulation
#define NUM_SIMULATIONS 1000000
#define NUM_ALIENS 100
#define PROB_INVASION 0.01

// Define the data structures for the simulation
typedef struct {
  int x;
  int y;
  int speed;
} Alien;

typedef struct {
  int x;
  int y;
  int size;
} Earth;

// Define the functions for the simulation
void initializeSimulation(Alien *aliens, Earth *earth);
void updateSimulation(Alien *aliens, Earth *earth);
int checkForInvasion(Alien *aliens, Earth *earth);

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the simulation
  Alien aliens[NUM_ALIENS];
  Earth earth;
  initializeSimulation(aliens, &earth);

  // Run the simulation
  int numInvasions = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    updateSimulation(aliens, &earth);
    if (checkForInvasion(aliens, &earth)) {
      numInvasions++;
    }
  }

  // Print the results of the simulation
  printf("The probability of an alien invasion is %f\n", (double)numInvasions / NUM_SIMULATIONS);

  return 0;
}

// Initialize the simulation
void initializeSimulation(Alien *aliens, Earth *earth) {
  // Initialize the aliens
  for (int i = 0; i < NUM_ALIENS; i++) {
    aliens[i].x = rand() % 1000;
    aliens[i].y = rand() % 1000;
    aliens[i].speed = rand() % 10;
  }

  // Initialize the earth
  earth->x = 500;
  earth->y = 500;
  earth->size = 100;
}

// Update the simulation
void updateSimulation(Alien *aliens, Earth *earth) {
  // Update the aliens
  for (int i = 0; i < NUM_ALIENS; i++) {
    aliens[i].x += aliens[i].speed;
    aliens[i].y += aliens[i].speed;

    // Check if the alien has reached the earth
    if (aliens[i].x < earth->x + earth->size &&
        aliens[i].x > earth->x - earth->size &&
        aliens[i].y < earth->y + earth->size &&
        aliens[i].y > earth->y - earth->size) {
      aliens[i].x = rand() % 1000;
      aliens[i].y = rand() % 1000;
    }
  }
}

// Check for invasion
int checkForInvasion(Alien *aliens, Earth *earth) {
  // Check if any alien has reached the earth
  for (int i = 0; i < NUM_ALIENS; i++) {
    if (aliens[i].x < earth->x + earth->size &&
        aliens[i].x > earth->x - earth->size &&
        aliens[i].y < earth->y + earth->size &&
        aliens[i].y > earth->y - earth->size) {
      return 1;
    }
  }

  // No alien has reached the earth, so there is no invasion
  return 0;
}