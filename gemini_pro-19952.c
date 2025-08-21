//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of years to simulate
#define YEARS 100

// Define the possible events that can happen each year
#define EVENT_NONE 0
#define EVENT_RADIATION 1
#define EVENT_MUTATION 2
#define EVENT_FAMINE 3
#define EVENT_WAR 4
#define EVENT_HOPE 5

// Define the probabilities of each event happening
#define PROB_NONE 0.5
#define PROB_RADIATION 0.1
#define PROB_MUTATION 0.1
#define PROB_FAMINE 0.1
#define PROB_WAR 0.1
#define PROB_HOPE 0.1

// Define the effects of each event
#define EFFECT_RADIATION -10
#define EFFECT_MUTATION -5
#define EFFECT_FAMINE -15
#define EFFECT_WAR -20
#define EFFECT_HOPE 10

// Define the starting population
#define POPULATION 1000

// Define the minimum population required for survival
#define MIN_POPULATION 100

// Define the maximum population possible
#define MAX_POPULATION 10000

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the population
  int population = POPULATION;

  // Simulate the passage of time
  for (int year = 0; year < YEARS; year++) {
    // Get a random event
    int event = rand() % 100;

    // Apply the effects of the event
    switch (event) {
      case EVENT_NONE:
        break;
      case EVENT_RADIATION:
        population += EFFECT_RADIATION;
        break;
      case EVENT_MUTATION:
        population += EFFECT_MUTATION;
        break;
      case EVENT_FAMINE:
        population += EFFECT_FAMINE;
        break;
      case EVENT_WAR:
        population += EFFECT_WAR;
        break;
      case EVENT_HOPE:
        population += EFFECT_HOPE;
        break;
    }

    // Check if the population has fallen below the minimum
    if (population < MIN_POPULATION) {
      printf("The human race has gone extinct in year %d.\n", year);
      return 0;
    }

    // Check if the population has reached the maximum
    if (population > MAX_POPULATION) {
      population = MAX_POPULATION;
    }

    // Print the population
    printf("Year %d: Population = %d\n", year, population);
  }

  // Print the final population
  printf("The human race survived %d years.\n", YEARS);

  return 0;
}