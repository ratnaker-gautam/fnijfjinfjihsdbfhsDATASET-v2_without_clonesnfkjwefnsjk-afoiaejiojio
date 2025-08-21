//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.6
#define CLOUDY_PROB 0.2
#define RAINY_PROB 0.1
#define SNOWY_PROB 0.1

// Generate a random weather condition
int generate_weather() {
  double r = (double)rand() / RAND_MAX;
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
    return RAINY;
  } else {
    return SNOWY;
  }
}

// Print the weather condition
void print_weather(int weather) {
  switch (weather) {
    case SUNNY:
      printf("Sunny");
      break;
    case CLOUDY:
      printf("Cloudy");
      break;
    case RAINY:
      printf("Rainy");
      break;
    case SNOWY:
      printf("Snowy");
      break;
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the weather conditions for the next 7 days
  int weather[7];
  for (int i = 0; i < 7; i++) {
    weather[i] = generate_weather();
  }

  // Print the weather conditions for the next 7 days
  printf("The weather forecast for the next 7 days is:\n");
  for (int i = 0; i < 7; i++) {
    printf("Day %d: ", i + 1);
    print_weather(weather[i]);
    printf("\n");
  }

  return 0;
}