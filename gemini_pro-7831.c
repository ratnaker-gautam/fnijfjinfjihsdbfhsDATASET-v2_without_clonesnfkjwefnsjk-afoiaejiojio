//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible weather conditions.
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define WINDY 3

// Define the probability of each weather condition.
#define SUNNY_PROB 0.5
#define RAINY_PROB 0.25
#define SNOWY_PROB 0.125
#define WINDY_PROB 0.125

// Define the maximum number of days to simulate.
#define MAX_DAYS 100

// Generate a random weather condition.
int get_weather() {
  double r = (double)rand() / (double)RAND_MAX;
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < RAINY_PROB) {
    return RAINY;
  } else if (r < SNOWY_PROB) {
    return SNOWY;
  } else {
    return WINDY;
  }
}

// Print the weather condition.
void print_weather(int weather) {
  switch (weather) {
    case SUNNY:
      printf("Sunny\n");
      break;
    case RAINY:
      printf("Rainy\n");
      break;
    case SNOWY:
      printf("Snowy\n");
      break;
    case WINDY:
      printf("Windy\n");
      break;
  }
}

// Simulate the weather for a given number of days.
void simulate_weather(int days) {
  if (days <= 0) {
    return;
  }

  int weather = get_weather();
  print_weather(weather);

  // Recursively simulate the weather for the remaining days.
  simulate_weather(days - 1);
}

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Simulate the weather for the maximum number of days.
  simulate_weather(MAX_DAYS);

  return 0;
}