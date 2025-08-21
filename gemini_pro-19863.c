//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3
#define SNOWY 4

// Define the colors for the weather conditions
#define SUNNY_COLOR "\x1b[33m"
#define CLOUDY_COLOR "\x1b[36m"
#define RAINY_COLOR "\x1b[34m"
#define STORMY_COLOR "\x1b[31m"
#define SNOWY_COLOR "\x1b[37m"

// Define the symbols for the weather conditions
#define SUNNY_SYMBOL "☀"
#define CLOUDY_SYMBOL "☁"
#define RAINY_SYMBOL "☔"
#define STORMY_SYMBOL "⚡"
#define SNOWY_SYMBOL "❄"

// Define the probabilities for each weather condition
#define SUNNY_PROBABILITY 0.4
#define CLOUDY_PROBABILITY 0.3
#define RAINY_PROBABILITY 0.2
#define STORMY_PROBABILITY 0.05
#define SNOWY_PROBABILITY 0.05

// Get a random number between 0 and 1
double get_random_number() {
  return (double)rand() / (double)RAND_MAX;
}

// Get a random weather condition
int get_random_weather_condition() {
  double random_number = get_random_number();

  if (random_number < SUNNY_PROBABILITY) {
    return SUNNY;
  } else if (random_number < SUNNY_PROBABILITY + CLOUDY_PROBABILITY) {
    return CLOUDY;
  } else if (random_number < SUNNY_PROBABILITY + CLOUDY_PROBABILITY + RAINY_PROBABILITY) {
    return RAINY;
  } else if (random_number < SUNNY_PROBABILITY + CLOUDY_PROBABILITY + RAINY_PROBABILITY + STORMY_PROBABILITY) {
    return STORMY;
  } else {
    return SNOWY;
  }
}

// Print the weather forecast
void print_weather_forecast(int weather_condition) {
  switch (weather_condition) {
    case SUNNY:
      printf(SUNNY_COLOR "%s Sunny\n", SUNNY_SYMBOL);
      break;
    case CLOUDY:
      printf(CLOUDY_COLOR "%s Cloudy\n", CLOUDY_SYMBOL);
      break;
    case RAINY:
      printf(RAINY_COLOR "%s Rainy\n", RAINY_SYMBOL);
      break;
    case STORMY:
      printf(STORMY_COLOR "%s Stormy\n", STORMY_SYMBOL);
      break;
    case SNOWY:
      printf(SNOWY_COLOR "%s Snowy\n", SNOWY_SYMBOL);
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Get a random weather condition
  int weather_condition = get_random_weather_condition();

  // Print the weather forecast
  print_weather_forecast(weather_condition);

  return 0;
}