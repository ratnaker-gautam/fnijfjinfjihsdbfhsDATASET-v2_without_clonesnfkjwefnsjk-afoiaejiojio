//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the transition probabilities
#define SUNNY_TO_CLOUDY 0.2
#define CLOUDY_TO_SUNNY 0.3
#define CLOUDY_TO_RAINY 0.4
#define RAINY_TO_CLOUDY 0.5
#define RAINY_TO_STORMY 0.1
#define STORMY_TO_RAINY 0.6

// Define the number of days to simulate
#define NUM_DAYS 100

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather conditions
  int weather = SUNNY;

  // Simulate the weather for the specified number of days
  for (int i = 0; i < NUM_DAYS; i++) {
    // Print the current weather conditions
    printf("Day %d: ", i);
    switch (weather) {
      case SUNNY:
        printf("Sunny\n");
        break;
      case CLOUDY:
        printf("Cloudy\n");
        break;
      case RAINY:
        printf("Rainy\n");
        break;
      case STORMY:
        printf("Stormy\n");
        break;
    }

    // Update the weather conditions based on the transition probabilities
    double random = (double)rand() / RAND_MAX;
    if (weather == SUNNY) {
      if (random < SUNNY_TO_CLOUDY) {
        weather = CLOUDY;
      }
    } else if (weather == CLOUDY) {
      if (random < CLOUDY_TO_SUNNY) {
        weather = SUNNY;
      } else if (random < CLOUDY_TO_RAINY) {
        weather = RAINY;
      }
    } else if (weather == RAINY) {
      if (random < RAINY_TO_CLOUDY) {
        weather = CLOUDY;
      } else if (random < RAINY_TO_STORMY) {
        weather = STORMY;
      }
    } else if (weather == STORMY) {
      if (random < STORMY_TO_RAINY) {
        weather = RAINY;
      }
    }
  }

  return 0;
}