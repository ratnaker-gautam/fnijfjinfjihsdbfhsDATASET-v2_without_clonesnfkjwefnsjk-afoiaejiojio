//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the colors for each weather condition
#define SUNNY_COLOR "\x1B[33m"
#define CLOUDY_COLOR "\x1B[36m"
#define RAINY_COLOR "\x1B[34m"
#define STORMY_COLOR "\x1B[31m"

// Define the emojis for each weather condition
#define SUNNY_EMOJI "☀️"
#define CLOUDY_EMOJI "☁️"
#define RAINY_EMOJI "🌧️"
#define STORMY_EMOJI "🌩️"

// Define the probabilities for each weather condition
#define SUNNY_PROBABILITY 0.6
#define CLOUDY_PROBABILITY 0.2
#define RAINY_PROBABILITY 0.1
#define STORMY_PROBABILITY 0.1

// Generate a random weather condition
int generate_weather() {
  double random_number = (double)rand() / RAND_MAX;
  if (random_number < SUNNY_PROBABILITY) {
    return SUNNY;
  } else if (random_number < SUNNY_PROBABILITY + CLOUDY_PROBABILITY) {
    return CLOUDY;
  } else if (random_number < SUNNY_PROBABILITY + CLOUDY_PROBABILITY + RAINY_PROBABILITY) {
    return RAINY;
  } else {
    return STORMY;
  }
}

// Print the weather forecast
void print_weather(int weather) {
  switch (weather) {
    case SUNNY:
      printf("%s%s%s - Sunny\n", SUNNY_COLOR, SUNNY_EMOJI, "\x1B[0m");
      break;
    case CLOUDY:
      printf("%s%s%s - Cloudy\n", CLOUDY_COLOR, CLOUDY_EMOJI, "\x1B[0m");
      break;
    case RAINY:
      printf("%s%s%s - Rainy\n", RAINY_COLOR, RAINY_EMOJI, "\x1B[0m");
      break;
    case STORMY:
      printf("%s%s%s - Stormy\n", STORMY_COLOR, STORMY_EMOJI, "\x1B[0m");
      break;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the weather forecast
  int weather = generate_weather();

  // Print the weather forecast
  print_weather(weather);

  return 0;
}