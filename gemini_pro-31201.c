//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather states
#define SUNNY 0
#define RAINY 1
#define STORMY 2
#define DUSTY 3

// Define the probability of each weather state
#define SUNNY_PROB 0.5
#define RAINY_PROB 0.25
#define STORMY_PROB 0.15
#define DUSTY_PROB 0.1

// Define the duration of each weather state (in days)
#define SUNNY_DURATION 1
#define RAINY_DURATION 2
#define STORMY_DURATION 3
#define DUSTY_DURATION 4

// Function to generate a random weather state
int generate_weather() {
  // Get a random number between 0 and 1
  double r = (double)rand() / (double)RAND_MAX;

  // Use the random number to determine the weather state
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + RAINY_PROB) {
    return RAINY;
  } else if (r < SUNNY_PROB + RAINY_PROB + STORMY_PROB) {
    return STORMY;
  } else {
    return DUSTY;
  }
}

// Function to simulate the weather
void simulate_weather() {
  // Initialize the weather state
  int weather = SUNNY;

  // Initialize the day counter
  int day = 0;

  // Simulate the weather for 100 days
  while (day < 100) {
    // Generate a new weather state
    weather = generate_weather();

    // Print the weather state
    switch (weather) {
      case SUNNY:
        printf("Day %d: The sun shines brightly in the sky.\n", day);
        break;
      case RAINY:
        printf("Day %d: The rain pours down, washing away the dust.\n", day);
        break;
      case STORMY:
        printf("Day %d: The storm rages, bringing thunder and lightning.\n", day);
        break;
      case DUSTY:
        printf("Day %d: The dust swirls in the wind, obscuring the sun.\n", day);
        break;
    }

    // Increment the day counter
    day++;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the weather
  simulate_weather();

  return 0;
}