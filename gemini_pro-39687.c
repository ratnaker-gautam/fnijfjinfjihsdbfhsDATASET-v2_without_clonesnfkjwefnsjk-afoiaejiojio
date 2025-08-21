//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.4
#define CLOUDY_PROB 0.3
#define RAINY_PROB 0.2
#define SNOWY_PROB 0.1

// Declare the weather array
int weather[100];

// Generate the weather for the next 100 days
void generate_weather() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the weather for each day
  for (int i = 0; i < 100; i++) {
    // Generate a random number between 0 and 99
    int r = rand() % 100;

    // Determine the weather condition based on the random number
    if (r < SUNNY_PROB * 100) {
      weather[i] = SUNNY;
    } else if (r < (SUNNY_PROB + CLOUDY_PROB) * 100) {
      weather[i] = CLOUDY;
    } else if (r < (SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) * 100) {
      weather[i] = RAINY;
    } else {
      weather[i] = SNOWY;
    }
  }
}

// Print the weather for the next 100 days
void print_weather() {
  // Print the header
  printf("Weather Forecast for the Next 100 Days\n");
  printf("-------------------------------------\n");

  // Print the weather for each day
  for (int i = 0; i < 100; i++) {
    switch (weather[i]) {
      case SUNNY:
        printf("Day %d: Sunny\n", i + 1);
        break;
      case CLOUDY:
        printf("Day %d: Cloudy\n", i + 1);
        break;
      case RAINY:
        printf("Day %d: Rainy\n", i + 1);
        break;
      case SNOWY:
        printf("Day %d: Snowy\n", i + 1);
        break;
    }
  }
}

// Main function
int main() {
  // Generate the weather
  generate_weather();

  // Print the weather
  print_weather();

  return 0;
}