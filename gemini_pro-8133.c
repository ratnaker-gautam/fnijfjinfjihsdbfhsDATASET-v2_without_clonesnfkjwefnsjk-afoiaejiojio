//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the probability of each weather type
#define SUNNY_PROB 0.6
#define CLOUDY_PROB 0.2
#define RAINY_PROB 0.1
#define STORMY_PROB 0.1

// Define the number of days in the simulation
#define NUM_DAYS 30

// Define the array to store the weather data
int weather[NUM_DAYS];

// Function to generate a random weather type
int generate_weather() {
  // Get a random number between 0 and 1
  double r = (double)rand() / (double)RAND_MAX;

  // Determine the weather type based on the random number
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
    return RAINY;
  } else {
    return STORMY;
  }
}

// Function to print the weather data
void print_weather() {
  for (int i = 0; i < NUM_DAYS; i++) {
    switch (weather[i]) {
      case SUNNY:
        printf("Sunny");
        break;
      case CLOUDY:
        printf("Cloudy");
        break;
      case RAINY:
        printf("Rainy");
        break;
      case STORMY:
        printf("Stormy");
        break;
    }

    if (i < NUM_DAYS - 1) {
      printf(", ");
    }
  }

  printf("\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the weather data
  for (int i = 0; i < NUM_DAYS; i++) {
    weather[i] = generate_weather();
  }

  // Print the weather data
  print_weather();

  return 0;
}