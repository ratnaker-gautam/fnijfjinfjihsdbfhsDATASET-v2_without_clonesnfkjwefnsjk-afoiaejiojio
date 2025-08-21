//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.3
#define RAINING_PROB 0.1
#define SNOWING_PROB 0.1

// Define the number of days to simulate
#define NUM_DAYS 100

// Function to generate a random weather condition
int generate_weather() {
  double r = (double)rand() / RAND_MAX;
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINING_PROB) {
    return RAINING;
  } else {
    return SNOWING;
  }
}

// Function to print the weather condition
void print_weather(int weather) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINING:
      printf("The weather is raining.\n");
      break;
    case SNOWING:
      printf("The weather is snowing.\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the weather for each day
  int weather[NUM_DAYS];
  for (int i = 0; i < NUM_DAYS; i++) {
    weather[i] = generate_weather();
  }

  // Print the weather for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("Day %d: ", i + 1);
    print_weather(weather[i]);
  }

  return 0;
}