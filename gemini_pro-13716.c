//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define WINDY 3

// Define the temperature ranges
#define COLD -10
#define MILD 10
#define WARM 20
#define HOT 30

// Define the wind speed ranges
#define CALM 0
#define BREEZY 10
#define WINDY 20
#define GALE 30

// Define the probability of each weather type
#define SUNNY_PROB 0.5
#define RAINY_PROB 0.25
#define SNOWY_PROB 0.15
#define WINDY_PROB 0.10

// Define the probability of each temperature range
#define COLD_PROB 0.2
#define MILD_PROB 0.4
#define WARM_PROB 0.3
#define HOT_PROB 0.1

// Define the probability of each wind speed range
#define CALM_PROB 0.4
#define BREEZY_PROB 0.3
#define WINDY_PROB 0.2
#define GALE_PROB 0.1

// Generate a random number between 0 and 1
double rand_double() {
  return (double)rand() / (double)RAND_MAX;
}

// Generate a random weather type
int rand_weather() {
  double r = rand_double();
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + RAINY_PROB) {
    return RAINY;
  } else if (r < SUNNY_PROB + RAINY_PROB + SNOWY_PROB) {
    return SNOWY;
  } else {
    return WINDY;
  }
}

// Generate a random temperature range
int rand_temperature() {
  double r = rand_double();
  if (r < COLD_PROB) {
    return COLD;
  } else if (r < COLD_PROB + MILD_PROB) {
    return MILD;
  } else if (r < COLD_PROB + MILD_PROB + WARM_PROB) {
    return WARM;
  } else {
    return HOT;
  }
}

// Generate a random wind speed range
int rand_wind_speed() {
  double r = rand_double();
  if (r < CALM_PROB) {
    return CALM;
  } else if (r < CALM_PROB + BREEZY_PROB) {
    return BREEZY;
  } else if (r < CALM_PROB + BREEZY_PROB + WINDY_PROB) {
    return WINDY;
  } else {
    return GALE;
  }
}

// Print the weather forecast
void print_weather(int weather, int temperature, int wind_speed) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny.");
      break;
    case RAINY:
      printf("The weather is rainy.");
      break;
    case SNOWY:
      printf("The weather is snowy.");
      break;
    case WINDY:
      printf("The weather is windy.");
      break;
  }

  switch (temperature) {
    case COLD:
      printf(" The temperature is cold.");
      break;
    case MILD:
      printf(" The temperature is mild.");
      break;
    case WARM:
      printf(" The temperature is warm.");
      break;
    case HOT:
      printf(" The temperature is hot.");
      break;
  }

  switch (wind_speed) {
    case CALM:
      printf(" The wind is calm.");
      break;
    case BREEZY:
      printf(" The wind is breezy.");
      break;
    case WINDY:
      printf(" The wind is windy.");
      break;
    case GALE:
      printf(" The wind is a gale.");
      break;
  }

  printf("\n");
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the weather forecast
  int weather = rand_weather();
  int temperature = rand_temperature();
  int wind_speed = rand_wind_speed();

  // Print the weather forecast
  print_weather(weather, temperature, wind_speed);

  return 0;
}