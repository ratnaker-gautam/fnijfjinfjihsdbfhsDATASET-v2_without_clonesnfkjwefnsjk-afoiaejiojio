//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the transition probabilities
#define SUNNY_TO_CLOUDY 0.2
#define SUNNY_TO_RAINY 0.1
#define SUNNY_TO_STORMY 0.05
#define CLOUDY_TO_SUNNY 0.1
#define CLOUDY_TO_RAINY 0.2
#define CLOUDY_TO_STORMY 0.05
#define RAINY_TO_SUNNY 0.05
#define RAINY_TO_CLOUDY 0.1
#define RAINY_TO_STORMY 0.05
#define STORMY_TO_SUNNY 0.01
#define STORMY_TO_CLOUDY 0.05
#define STORMY_TO_RAINY 0.05

// Define the weather names
char *weather_names[] = {"Sunny", "Cloudy", "Rainy", "Stormy"};

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather
  int weather = SUNNY;

  // Print the initial weather
  printf("The weather is %s.\n", weather_names[weather]);

  // Simulate the weather for 100 days
  for (int i = 0; i < 100; i++) {
    // Get a random number between 0 and 1
    double r = (double)rand() / RAND_MAX;

    // Transition to the next weather state
    switch (weather) {
      case SUNNY:
        if (r < SUNNY_TO_CLOUDY) {
          weather = CLOUDY;
        } else if (r < SUNNY_TO_RAINY) {
          weather = RAINY;
        } else if (r < SUNNY_TO_STORMY) {
          weather = STORMY;
        }
        break;
      case CLOUDY:
        if (r < CLOUDY_TO_SUNNY) {
          weather = SUNNY;
        } else if (r < CLOUDY_TO_RAINY) {
          weather = RAINY;
        } else if (r < CLOUDY_TO_STORMY) {
          weather = STORMY;
        }
        break;
      case RAINY:
        if (r < RAINY_TO_SUNNY) {
          weather = SUNNY;
        } else if (r < RAINY_TO_CLOUDY) {
          weather = CLOUDY;
        } else if (r < RAINY_TO_STORMY) {
          weather = STORMY;
        }
        break;
      case STORMY:
        if (r < STORMY_TO_SUNNY) {
          weather = SUNNY;
        } else if (r < STORMY_TO_CLOUDY) {
          weather = CLOUDY;
        } else if (r < STORMY_TO_RAINY) {
          weather = RAINY;
        }
        break;
    }

    // Print the current weather
    printf("The weather is %s.\n", weather_names[weather]);
  }

  return 0;
}