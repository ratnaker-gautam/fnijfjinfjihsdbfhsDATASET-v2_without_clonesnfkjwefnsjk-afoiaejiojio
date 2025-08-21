//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3
#define SNOWY 4

// Temperature ranges
#define MIN_TEMP -20
#define MAX_TEMP 40

// Probability of each weather condition
#define SUNNY_PROB 0.4
#define CLOUDY_PROB 0.3
#define RAINY_PROB 0.2
#define STORMY_PROB 0.05
#define SNOWY_PROB 0.05

// Function to generate a random number between two values
int random_range(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Function to generate a random weather condition
int random_weather() {
  double r = (double)rand() / RAND_MAX;
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
    return RAINY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB + STORMY_PROB) {
    return STORMY;
  } else {
    return SNOWY;
  }
}

// Function to generate a random temperature
int random_temperature() {
  return random_range(MIN_TEMP, MAX_TEMP);
}

// Function to print the weather forecast
void print_weather(int weather, int temperature) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny today.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy today.\n");
      break;
    case RAINY:
      printf("The weather is rainy today.\n");
      break;
    case STORMY:
      printf("The weather is stormy today.\n");
      break;
    case SNOWY:
      printf("The weather is snowy today.\n");
      break;
  }
  printf("The temperature is %d degrees Celsius.\n", temperature);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  int weather = random_weather();
  int temperature = random_temperature();

  // Print the weather forecast
  print_weather(weather, temperature);

  return 0;
}