//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define WINDY 3
#define STORMY 4

// Define the probability of each weather condition
#define SUNNY_PROBABILITY 0.4
#define RAINY_PROBABILITY 0.3
#define SNOWY_PROBABILITY 0.2
#define WINDY_PROBABILITY 0.1
#define STORMY_PROBABILITY 0.05

// Get a random weather condition
int get_random_weather_condition() {
  // Get a random number between 0 and 1
  double random_number = ((double) rand()) / (RAND_MAX);

  // Determine the weather condition based on the random number
  if (random_number < SUNNY_PROBABILITY) {
    return SUNNY;
  } else if (random_number < SUNNY_PROBABILITY + RAINY_PROBABILITY) {
    return RAINY;
  } else if (random_number < SUNNY_PROBABILITY + RAINY_PROBABILITY + SNOWY_PROBABILITY) {
    return SNOWY;
  } else if (random_number < SUNNY_PROBABILITY + RAINY_PROBABILITY + SNOWY_PROBABILITY + WINDY_PROBABILITY) {
    return WINDY;
  } else {
    return STORMY;
  }
}

// Print the weather condition
void print_weather_condition(int weather_condition) {
  switch (weather_condition) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case SNOWY:
      printf("The weather is snowy.\n");
      break;
    case WINDY:
      printf("The weather is windy.\n");
      break;
    case STORMY:
      printf("The weather is stormy.\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Get a random weather condition
  int weather_condition = get_random_weather_condition();

  // Print the weather condition
  print_weather_condition(weather_condition);

  return 0;
}